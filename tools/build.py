#!/usr/bin/env python3
"""Build the tools of one Apple cmds repository as Mach-O from a manifest.

Usage: build.py <repo> [--out DIR] [--only a,b] [-j N] [--sdk PATH] [--arch x86_64]
The manifest (manifest/<repo>.json) is generated from Apple's project file by
gen-manifest.py; this script then drives clang itself (no Xcode needed).
Result: OUT/<repo>/<tool> plus OUT/<repo>/build.log and OUT/<repo>/status.tsv
BSD-2-Clause.
"""
import argparse, json, os, re, shlex, subprocess, sys, shutil
from concurrent.futures import ThreadPoolExecutor

ap = argparse.ArgumentParser()
ap.add_argument('repo'); ap.add_argument('--out', default='out')
ap.add_argument('--only', default=''); ap.add_argument('-j', type=int, default=4)
ap.add_argument('--sdk', default=''); ap.add_argument('--arch', default='')
ap.add_argument('--upstream', default='upstream')
ap.add_argument('--probe', action='store_true', help='list the headers a tool needs that do not exist (clang -M -MG), build nothing')
a = ap.parse_args()
here = os.path.dirname(os.path.abspath(__file__))
root = os.path.dirname(here)
man = json.load(open(os.path.join(root, 'manifest', a.repo + '.json')))
overrides = {}
op = os.path.join(root, 'manifest', a.repo + '.overrides.json')
if os.path.exists(op): overrides = json.load(open(op))
src = os.path.abspath(os.path.join(a.upstream, a.repo)) if os.path.isabs(a.upstream) else os.path.join(root, a.upstream, a.repo)
out = os.path.abspath(os.path.join(a.out, a.repo)); os.makedirs(out, exist_ok=True)
sdk = a.sdk or subprocess.check_output(['xcrun', '--show-sdk-path']).decode().strip()
arch = a.arch or subprocess.check_output(['uname', '-m']).decode().strip()
proj = man.get('__project__', {}).get('settings', {})

def lst(v):
    if v is None: return []
    return v if isinstance(v, list) else shlex.split(v)
def clean(items):
    r = []
    for x in items:
        x = x.replace('$(SRCROOT)', src).replace('${SRCROOT}', src)
        if '$(' in x or '${' in x: continue
        r.append(x)
    return r

_index = {}
def resolve(s):
    p = os.path.join(src, s)
    if os.path.exists(p): return p
    parts = s.split('/')
    # doubled components (x/tests/tests/f) and group prefixes (Source/, Derived Files/)
    for i in range(1, len(parts)):
        q = os.path.join(src, *parts[i:])
        if os.path.exists(q): return q
    d = []
    for c in parts:
        if not d or d[-1] != c: d.append(c)
    q = os.path.join(src, *d)
    if os.path.exists(q): return q
    if not _index:
        for dp, dn, fn in os.walk(src):
            for f in fn: _index.setdefault(f, []).append(os.path.join(dp, f))
    c = _index.get(parts[-1], [])
    want = [x for x in c if x.endswith('/' + '/'.join(parts[-2:]))]
    if len(want) == 1: return want[0]
    if len(c) == 1: return c[0]
    return None

_hdirs = None
def header_dirs():
    # every directory of the project that holds a header (Apple's Xcode projects use per-target search paths)
    global _hdirs
    # built completely before it is published: the targets are built by several threads
    if _hdirs is None:
        h = []
        for dp, dn, fn in os.walk(src):
            dn[:] = [d for d in dn if d not in ('tests', 'test', '.git')]
            if any(f.endswith('.h') for f in fn): h.append(dp)
        _hdirs = sorted(h)
    return _hdirs

VERSIONS = {'shell_cmds': '329', 'file_cmds': '479', 'system_cmds': '1042.120.1', 'text_cmds': '199',
            'network_cmds': '741.100.2', 'adv_cmds': '237', 'diskdev_cmds': '757',
            'basic_cmds': '70', 'misc_cmds': '45', 'developer_cmds': '89', 'bash': '144',
            'patch_cmds': '75', 'awk': '40', 'less': '50', 'libarchive': '167.120.3'}
def xcconfig(path, seen=None):
    """Read an .xcconfig (with #include) into a dict of key -> string."""
    d = {}
    if not path or not os.path.exists(path): return d
    for ln in open(path, errors='replace'):
        ln = ln.split('//')[0].strip()
        m = re.match(r'#include\s+"(.+)"', ln)
        if m: d.update(xcconfig(os.path.join(os.path.dirname(path), m.group(1)))); continue
        m = re.match(r'([A-Z0-9_]+)(\[[^\]]*\])?\s*=\s*(.*)$', ln)
        if m and not m.group(2): d[m.group(1)] = m.group(3).replace('$(RC_ProjectSourceVersion)', VERSIONS.get(a.repo, '1')).replace('$(inherited)', '')
    return d

def gen_sh(out):
    """sh: the generated sources (nodes.c, syntax.c, builtins.c, token.h ...) that FreeBSD's Makefile makes with mknodes, mksyntax, mkbuiltins and mktokens (host tools,
    plain C and shell; Apple's project lists them as sh/BUILT/*).  Returns the directory."""
    g = os.path.join(out, '.gen', 'sh'); os.makedirs(g, exist_ok=True)
    s = os.path.join(src, 'sh')
    hostdefs = ['-DSHELL', '-w', '-I' + g, '-I' + s, '-D__FBSDID(x)=', '-D__printf0like(a,b)=']
    for tool in ('mknodes', 'mksyntax'):
        subprocess.run(['clang', '-isysroot', sdk] + hostdefs + [os.path.join(s, tool + '.c'), '-o', os.path.join(g, tool)], check=True, capture_output=True)
    for cmd in (['./mknodes', os.path.join(s, 'nodetypes'), os.path.join(s, 'nodes.c.pat')], ['./mksyntax'], ['sh', os.path.join(s, 'mkbuiltins'), s], ['sh', os.path.join(s, 'mktokens')]):
        r = subprocess.run(cmd, cwd=g, capture_output=True, text=True)
        if r.returncode: raise RuntimeError('sh generator %s: %s' % (cmd[0], r.stderr[-400:]))
    return g

def build(name):
    t = man[name]; ov = dict(overrides.get('__all__', {})); ov.update(overrides.get(name, {}))
    st = {}
    st.update(proj); st.update(t.get('settings', {}))
    xc = xcconfig(os.path.join(src, t['xcconfig'])) if t.get('xcconfig') else {}
    for k in ('OTHER_CFLAGS', 'OTHER_LDFLAGS', 'GCC_PREPROCESSOR_DEFINITIONS', 'HEADER_SEARCH_PATHS'):
        if k in xc: st[k] = (lst(st.get(k)) if k != 'GCC_PREPROCESSOR_DEFINITIONS' else []) + shlex.split(xc[k])
    defs = []
    for k in (proj, t.get('settings', {}), {'GCC_PREPROCESSOR_DEFINITIONS': xc.get('GCC_PREPROCESSOR_DEFINITIONS', '')}):
        defs += [d for d in lst(k.get('GCC_PREPROCESSOR_DEFINITIONS')) if '$(' not in d]
    cf = clean(lst(st.get('OTHER_CFLAGS')))
    lf = clean(lst(st.get('OTHER_LDFLAGS')))
    inc = [x for x in clean(lst(st.get('HEADER_SEARCH_PATHS'))) if x]
    std = st.get('GCC_C_LANGUAGE_STANDARD', 'gnu99')
    if std == 'compiler-default': std = 'gnu11'
    srcs = list(t['src'])
    # a static library of the same project (a dependency): its sources are compiled into the tool
    deplibs = set(); inlib = {}
    for l in t.get('libs', []):
        m = re.match(r'lib(.+)\.a$', os.path.basename(l))
        if not m: continue
        for k, v in man.items():
            if k != '__project__' and v.get('type', '').endswith('library.static') and (m.group(1) in (k, v.get('product'), v.get('settings', {}).get('PRODUCT_NAME')) or 'lib' + m.group(1) == k):
                srcs += v['src']; deplibs.add(l); inlib.update((x, k) for x in v['src']); break
    ys = dict((os.path.basename(x)[:-2], x) for v in man.values() if isinstance(v, dict) for x in v.get('src', []) if x.endswith('.y'))
    for dp, dn, fn in os.walk(src):
        for f in fn:
            if f.endswith('.y'): ys.setdefault(f[:-2], os.path.join(dp, f))
    srcs = [ys.get(os.path.basename(x)[:-2], x) if x.startswith('Derived Files') and x.endswith('.c') else x for x in srcs]
    srcs = list(dict.fromkeys(srcs)); srcs = [x.replace('$ROOT', root) for x in ov.get('src', srcs)]
    gen = None
    if any('/BUILT/' in x for x in srcs) and name == 'sh':
        try: gen = gen_sh(out)
        except Exception as e: return name, 'FAIL', str(e)
        srcs = [os.path.join(gen, os.path.basename(x)) if '/BUILT/' in x else x for x in srcs]
    prod = ov.get('product') or st.get('PRODUCT_NAME', name)
    if prod.startswith('$('): prod = name
    if ov.get('skip'): return name, 'SKIP', ov['skip']
    if all(('/tests/' in x or x.startswith('Derived Files')) for x in srcs): return name, 'SKIP', 'test helper'
    tmp = os.path.join(out, '.obj', name); os.makedirs(tmp, exist_ok=True)
    base = ['clang', '-arch', arch, '-isysroot', sdk, '-mmacosx-version-min=' + str(st.get('MACOSX_DEPLOYMENT_TARGET', '14.0')),
            '-O2', '-g0', '-w', '-std=' + std, '-I' + src, '-I' + os.path.join(src, name)]
    # "private": xnu's own headers (upstream/xnu-headers) in front of the SDK's, which hide the PRIVATE parts
    if ov.get('private'): base += ['-I' + os.path.join(root, 'upstream', 'xnu-headers'), '-DPRIVATE']
    # the directories of the tool's own sources come first (calendar.h of ncal, not of calendar)
    own = [os.path.dirname(p) for p in (resolve(x) for x in srcs) if p]
    base += [c.replace('$ROOT', root) for c in ov.get('cflags', []) if c.startswith('-I')]	# search order: before the sources' own directories
    base += ['-I' + d for d in dict.fromkeys(own)]
    base += ['-I' + os.path.join(root, 'include')] + ['-I' + d for d in header_dirs() if d.startswith(os.path.join(src, name) + '/')]
    base += ['-I' + d for d in header_dirs() if not d.startswith(os.path.join(src, name) + '/')]
    base += ['-D' + re.sub(r"=\\?'(\".*\")\\?'$", r'=\1', d).replace('\\"', '"').replace("\\'", "'") for d in defs] + ['-D' + d for d in ov.get('defs', [])]
    base += ['-Wno-implicit-function-declaration']
    base += ['-I' + i for i in inc] + cf + [c.replace('$ROOT', root) for c in ov.get('cflags', [])]
    if gen: base += ['-I' + gen]
    libobjs = {}; objs = []; log = ''; usecxx = [False]
    for s in sorted(srcs, key=lambda x: not x.endswith(('.y', '.defs'))):
        p = s if os.path.isabs(s) else resolve(s)
        if not p and s.endswith('.c') and 'Generated Source/' in s:
            # getconf: Apple's Xcode rule runs its awk stand-in for gperf on the .gperf files
            gp = resolve(s.replace('Generated Source/', '')[:-2] + '.gperf')
            if gp:
                p = os.path.join(tmp, os.path.basename(s))
                r = subprocess.run(['awk', '-f', os.path.join(os.path.dirname(gp), 'fake-gperf.awk'), gp], capture_output=True, text=True)
                if r.returncode: return name, 'FAIL', r.stderr[-800:]
                open(p, 'w').write(r.stdout)
        if not p: return name, 'FAIL', 'missing source ' + s
        if p.endswith('.y'):
            # parsers are generated once with byacc (public domain) into generated/<repo>/; no yacc/bison needed here
            b = os.path.basename(p)[:-2]
            g = os.path.join(root, 'generated', a.repo)
            if not os.path.exists(os.path.join(g, b + '.c')):
                g = tmp
                r = subprocess.run(['yacc', '-d', '-o', os.path.join(tmp, b + '.c'), p], cwd=tmp, capture_output=True, text=True)
                if r.returncode: return name, 'FAIL', r.stderr[-800:]
                if os.path.exists(os.path.join(tmp, b + '.h')): shutil.copy(os.path.join(tmp, b + '.h'), os.path.join(tmp, 'y.tab.h'))
            else:
                shutil.copy(os.path.join(g, b + '.c'), tmp); shutil.copy(os.path.join(g, b + '.h'), tmp)
                shutil.copy(os.path.join(g, b + '.h'), os.path.join(tmp, 'y.tab.h'))
            p = os.path.join(tmp, b + '.c')
        if p.endswith('.l'):
            c = os.path.join(tmp, os.path.basename(p)[:-2] + '.c')
            r = subprocess.run(['lex', '-o', c, p], cwd=tmp, capture_output=True, text=True); log += r.stderr
            if r.returncode: return name, 'FAIL', log
            p = c
        if p.endswith('.defs'):
            # a MIG interface: the client stubs and their header (Command Line Tools have mig)
            b = os.path.basename(p)[:-5]; c = os.path.join(tmp, b + 'User.c')
            r = subprocess.run(['xcrun', 'mig', '-arch', arch, '-isysroot', sdk] + [c.replace('$ROOT', root) for c in ov.get('cflags', []) if c.startswith('-I')] + ['-header', os.path.join(tmp, b + '.h'), '-user', c, '-server', '/dev/null', p], cwd=tmp, capture_output=True, text=True)
            if r.returncode: return name, 'FAIL', (r.stderr or r.stdout)[-800:]
            p = c
        if not p.endswith(('.c', '.m', '.mm', '.cc', '.cpp')): continue
        o = os.path.join(tmp, re.sub(r'[/]', '_', os.path.relpath(p, src if p.startswith(src) else tmp)) + '.o')
        cxx = p.endswith(('.cc', '.cpp', '.mm'))
        cmd = list(base)
        if cxx:
            cmd[0] = 'clang++'; cmd = [x for x in cmd if not x.startswith('-std=')] + ['-std=gnu++14']; usecxx[0] = True
        if a.probe:
            r = subprocess.run(cmd + ['-I' + tmp, '-M', '-MG', p], capture_output=True, text=True)
            deps = re.sub(r'\\\n', ' ', r.stdout).split(':', 1)[-1].split()
            miss = sorted(set(d for d in deps if not os.path.exists(d)))
            if miss or r.returncode: log += '%s: missing %s %s\n' % (os.path.basename(p), ' '.join(miss), (r.stderr or '')[-300:].replace('\n', ' '))
            continue
        r = subprocess.run(cmd + ['-I' + tmp, '-c', p, '-o', o], capture_output=True, text=True)
        if r.returncode: return name, 'FAIL', (r.stderr or r.stdout)[-1500:]
        (libobjs.setdefault(inlib[s], []) if s in inlib else objs).append(o)
    if a.probe: return name, 'PROBE', log or 'ok'
    libs = []
    for l in t.get('libs', []):
        if l in deplibs or os.path.basename(l).split('.')[0] in ov.get('droplibs', []): continue
        b = os.path.basename(l)
        m = re.match(r'lib(.+)\.(tbd|dylib|a)$', b)
        if m: libs.append('-l' + m.group(1))
        elif b.endswith('.framework'): libs += ['-framework', b[:-10]]
    libs += ov.get('libs', [])
    exe = os.path.join(out, prod)
    # a static library stays an archive: a symbol the tool defines itself (xmalloc of bash) wins over the library's
    for k, oo in libobjs.items():
        ar = os.path.join(tmp, 'lib%s.a' % re.sub(r'^lib', '', k))
        if os.path.exists(ar): os.unlink(ar)
        subprocess.run(['ar', 'rcs', ar] + oo, check=True, capture_output=True)
        objs.append(ar)
    r = subprocess.run(['clang++' if usecxx[0] else 'clang', '-arch', arch, '-isysroot', sdk, '-mmacosx-version-min=' + str(st.get('MACOSX_DEPLOYMENT_TARGET', '14.0'))] + objs + lf + libs + ['-o', exe],
                       capture_output=True, text=True)
    if r.returncode: return name, 'FAIL', (r.stderr or r.stdout)[-1500:]
    if ov.get('entitlements'):
        # signed with the entitlements Apple's project gives the tool, where a daemon asks for them (sysmond: com.apple.sysmond.client)
        r = subprocess.run(['codesign', '-s', '-', '-f', '--entitlements', os.path.join(src, ov['entitlements']), exe], capture_output=True, text=True)
        if r.returncode: return name, 'FAIL', r.stderr[-800:]
    return name, 'OK', prod

only = [x for x in a.only.split(',') if x]
names = [n for n, t in man.items() if n != '__project__' and t.get('type') == 'com.apple.product-type.tool'
         and not (n != 'test' and re.search(r'(^|_)tests?($|_)|_test', n)) and (not only or n in only)]
res = []
with ThreadPoolExecutor(a.j) as ex:
    for n, s, m in ex.map(build, sorted(names)):
        print('%-5s %-18s %s' % (s, n, m.replace('\n', ' | ')[:300]), flush=True); res.append((n, s, m))
with open(os.path.join(out, 'status.tsv'), 'w') as f:
    for n, s, m in res: f.write('%s\t%s\t%s\n' % (n, s, m.replace('\n', ' ')[:3000]))
ok = sum(1 for r in res if r[1] == 'OK'); print('built %d of %d' % (ok, len(res)))
