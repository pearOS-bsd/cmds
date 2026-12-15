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

def build(name):
    t = man[name]; ov = overrides.get(name, {})
    st = {}
    st.update(proj); st.update(t.get('settings', {}))
    defs = []
    for k in (proj, t.get('settings', {})):
        defs += [d for d in lst(k.get('GCC_PREPROCESSOR_DEFINITIONS')) if '$(' not in d]
    cf = clean(lst(st.get('OTHER_CFLAGS')))
    lf = clean(lst(st.get('OTHER_LDFLAGS')))
    inc = [x for x in clean(lst(st.get('HEADER_SEARCH_PATHS'))) if x]
    std = st.get('GCC_C_LANGUAGE_STANDARD', 'gnu99')
    if std == 'compiler-default': std = 'gnu11'
    srcs = list(dict.fromkeys(t['src'])); srcs = ov.get('src', srcs)
    prod = ov.get('product') or st.get('PRODUCT_NAME', name)
    if prod.startswith('$('): prod = name
    if ov.get('skip'): return name, 'SKIP', ov['skip']
    tmp = os.path.join(out, '.obj', name); os.makedirs(tmp, exist_ok=True)
    base = ['clang', '-arch', arch, '-isysroot', sdk, '-mmacosx-version-min=' + str(st.get('MACOSX_DEPLOYMENT_TARGET', '14.0')),
            '-O2', '-g0', '-w', '-std=' + std, '-I' + src, '-I' + os.path.join(src, name)]
    base += ['-D' + d for d in defs] + ['-D' + d for d in ov.get('defs', [])]
    base += ['-I' + i for i in inc] + cf + ov.get('cflags', [])
    objs = []; log = ''
    for s in srcs:
        p = resolve(s)
        if not p: return name, 'FAIL', 'missing source ' + s
        if p.endswith('.y'):
            c = os.path.join(tmp, os.path.basename(p)[:-2] + '.c'); h = os.path.join(tmp, 'y.tab.h')
            r = subprocess.run(['yacc', '-d', '-o', c, p], cwd=tmp, capture_output=True, text=True); log += r.stderr
            if r.returncode: return name, 'FAIL', log
            p = c
        if p.endswith('.l'):
            c = os.path.join(tmp, os.path.basename(p)[:-2] + '.c')
            r = subprocess.run(['lex', '-o', c, p], cwd=tmp, capture_output=True, text=True); log += r.stderr
            if r.returncode: return name, 'FAIL', log
            p = c
        if not p.endswith(('.c', '.m', '.mm', '.cc', '.cpp')): continue
        o = os.path.join(tmp, re.sub(r'[/]', '_', os.path.relpath(p, src if p.startswith(src) else tmp)) + '.o')
        r = subprocess.run(base + ['-I' + tmp, '-c', p, '-o', o], capture_output=True, text=True)
        if r.returncode: return name, 'FAIL', (r.stderr or r.stdout)[-1500:]
        objs.append(o)
    libs = []
    for l in t.get('libs', []):
        b = os.path.basename(l)
        m = re.match(r'lib(.+)\.(tbd|dylib|a)$', b)
        if m: libs.append('-l' + m.group(1))
        elif b.endswith('.framework'): libs += ['-framework', b[:-10]]
    libs += ov.get('libs', [])
    exe = os.path.join(out, prod)
    r = subprocess.run(['clang', '-arch', arch, '-isysroot', sdk, '-mmacosx-version-min=' + str(st.get('MACOSX_DEPLOYMENT_TARGET', '14.0'))] + objs + lf + libs + ['-o', exe],
                       capture_output=True, text=True)
    if r.returncode: return name, 'FAIL', (r.stderr or r.stdout)[-1500:]
    return name, 'OK', prod

only = [x for x in a.only.split(',') if x]
names = [n for n, t in man.items() if n != '__project__' and t.get('type') == 'com.apple.product-type.tool'
         and not re.search(r'(^|_)tests?($|_)|_test', n) and (not only or n in only)]
res = []
with ThreadPoolExecutor(a.j) as ex:
    for n, s, m in ex.map(build, sorted(names)):
        print('%-5s %-18s %s' % (s, n, m.replace('\n', ' | ')[:300]), flush=True); res.append((n, s, m))
with open(os.path.join(out, 'status.tsv'), 'w') as f:
    for n, s, m in res: f.write('%s\t%s\t%s\n' % (n, s, m.replace('\n', ' ')[:500]))
ok = sum(1 for r in res if r[1] == 'OK'); print('built %d of %d' % (ok, len(res)))
