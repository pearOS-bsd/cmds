#!/usr/bin/env python3
"""Lay the built tools out at the Mac's paths.

  stage.py --out out --root out/root [--layout manifest/layout.tsv]

Every OUT/<repo>/<product> goes where macOS has a command of that name (mode,
hard links and symbolic links as the Mac has them).  Writes ROOT.list (path,
repository, mode, owner, group): the installer of the image reads it.
A built tool macOS does not install is left out and reported. BSD-2-Clause."""
import argparse, glob, os, shutil
ap = argparse.ArgumentParser()
ap.add_argument('--out', default='out'); ap.add_argument('--root', default='out/root')
ap.add_argument('--layout', default=os.path.join(os.path.dirname(__file__), '..', 'manifest', 'layout.tsv'))
a = ap.parse_args()
# file name our build gives -> name on the Mac, where they differ
ALIAS = {'locate.bigram': 'bigram', 'locate.code': 'code', 'bsdcpio': 'cpio'}
# one program under several names (Apple's xcodescripts and Makefiles link or copy them; macOS has some as separate copies)
VARIANTS = {'grep': 'egrep fgrep zegrep zfgrep bzgrep bzegrep bzfgrep', 'md5': 'md5sum sha1 sha1sum sha224 sha224sum sha256 sha256sum sha384 sha384sum sha512 sha512sum rmd160',
            'gzip': 'gunzip zcat gzcat', 'compress': 'uncompress', 'chown': 'chgrp', 'test': '[', 'stat': 'readlink', 'rm': 'unlink', 'ln': 'link',
            'cksum': 'sum', 'bintrans': 'base64 b64encode b64decode uuencode uudecode', 'id': 'groups whoami', 'pkill': 'pgrep', 'who': '', 'hexdump': 'od'}
built = {}
for f in sorted(glob.glob(os.path.join(a.out, '*', 'status.tsv'))):
    repo = os.path.basename(os.path.dirname(f))
    for ln in open(f):
        t = ln.rstrip('\n').split('\t')
        if len(t) > 2 and t[1] == 'OK':
            built.setdefault(t[2], (repo, os.path.join(a.out, repo, t[2]), t[0]))
# commands that are shell scripts in the sources (shar, lorder, pagesize, zgrep ...)
up = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'upstream')
SKIP_SCRIPTS = {'dirs_cleaner', 'fuser'}	# a unit test; a Perl script (no Perl of Apple's here)
for f in glob.glob(os.path.join(up, '*', '*', '*.sh')):
    b = os.path.basename(f)[:-3]
    if b not in SKIP_SCRIPTS and b not in built and '/xcodescripts/' not in f and '/tests/' not in f: built[b] = (os.path.relpath(f, up).split(os.sep)[0], f, b)
rows = [ln.rstrip('\n').split('\t') for ln in open(a.layout)]
byname = {}
for r in rows: byname.setdefault(os.path.basename(r[0]), []).append(r)
# the file that each path ends up being: follow hard links and links inside the layout
bypath = {r[0]: r for r in rows}
def real(r, n=0):
    k = r[3]
    if k == 'file' or n > 5: return r
    t = k.split(':', 1)[1]
    t = os.path.normpath(os.path.join(os.path.dirname(r[0]), t))
    return real(bypath[t], n + 1) if t in bypath else r
shutil.rmtree(a.root, ignore_errors=True)
placed = {}; used = set(); listing = []
# the names that are one file on the Mac (egrep, fgrep and grep; base64 and bintrans; [ and test): one built name serves them all
group = {}
for r in rows: group.setdefault(real(r)[0], []).append(os.path.basename(r[0]))
for r in rows:
    path, mode, own, kind = r
    main = real(r)
    name = None
    # (the xcrun shims of /usr/bin are one inode too: a large group says nothing about what a name is)
    shim = len(group[main[0]]) > 20
    for cand in [os.path.basename(path)] + ([] if shim else [os.path.basename(main[0])] + group[main[0]]):
        for p in built:
            if p == cand or ALIAS.get(p) == cand: name = name or p
    if not name:
        for p, v in VARIANTS.items():
            if p in built and os.path.basename(path) in v.split(): name = p
    if not name: continue
    repo, src, target = built[name]
    if path == '/usr/bin/strip':
        # on the Mac an xcrun shim that runs the Command Line Tools' strip; here a script that runs it from where that one is, so it names itself as Apple's does
        real_path = '/Library/Developer/CommandLineTools/usr/bin/strip'
        os.makedirs(os.path.dirname(a.root + real_path), exist_ok=True); os.makedirs(a.root + '/usr/bin', exist_ok=True)
        shutil.copyfile(src, a.root + real_path); os.chmod(a.root + real_path, 0o755); used.add(name)
        open(a.root + path, 'w').write('#!/bin/sh\nexec %s "$@"\n' % real_path); os.chmod(a.root + path, 0o755)
        listing.append('%s\t%s\t755\troot\twheel\tfile' % (real_path, repo)); listing.append('%s\t%s\t755\troot\twheel\tfile' % (path, repo))
        continue
    dst = a.root + path
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    used.add(name)
    if kind.startswith('link:'):
        os.symlink(kind[5:], dst)
    elif name in placed:
        os.link(placed[name], dst)
    else:
        shutil.copyfile(src, dst); os.chmod(dst, 0o755); placed[name] = dst
    u, g = own.split(':')
    listing.append('%s\t%s\t%s\t%s\t%s\t%s' % (path, repo, mode, u, g, kind if kind.startswith('link:') else 'file'))
# zsh is a tree (modules, functions), built by build-zsh.sh
z = os.path.join(a.out, 'zsh', 'root')
if os.path.isdir(z):
    for dp, dn, fn in os.walk(z):
        for f in sorted(fn):
            src = os.path.join(dp, f); path = src[len(z):]; dst = a.root + path
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            if os.path.islink(src): os.symlink(os.readlink(src), dst); kind = 'link:' + os.readlink(src)
            else: shutil.copyfile(src, dst); os.chmod(dst, os.stat(src).st_mode & 0o777); kind = 'file'
            listing.append('%s\t%s\t%o\t%s\t%s\t%s' % (path, 'zsh', os.lstat(src).st_mode & 0o777, 'root', 'wheel', kind))
    used.add('zsh')
# man's configuration, at the Mac's path
if 'man' in used:
    os.makedirs(a.root + '/private/etc', exist_ok=True)
    shutil.copyfile(os.path.join(up, 'man', 'man', 'man.conf'), a.root + '/private/etc/man.conf')
    listing.append('/private/etc/man.conf\tman\t644\troot\twheel\tfile')
# the PAM stacks of the tools that log users in, from the same projects, at the Mac's path (/etc is /private/etc there)
PAM = {'su': [('shell_cmds/su/su.pam', 'su')], 'login': [('system_cmds/login/pam.d/login', 'login'), ('system_cmds/login/pam.d/login.term', 'login.term')],
       'passwd': [('system_cmds/passwd/passwd.pam', 'passwd')], 'chkpasswd': [('system_cmds/chkpasswd/chkpasswd.pam', 'chkpasswd')]}
for tool, files in PAM.items():
    if tool not in used: continue
    for src, name in files:
        os.makedirs(a.root + '/private/etc/pam.d', exist_ok=True)
        shutil.copyfile(os.path.join(up, src), a.root + '/private/etc/pam.d/' + name); os.chmod(a.root + '/private/etc/pam.d/' + name, 0o644)
        listing.append('/private/etc/pam.d/%s\t%s\t644\troot\twheel\tfile' % (name, src.split('/')[0]))
open(a.root + '.list', 'w').write('\n'.join(listing) + '\n')
left = sorted(set(built) - used)
print('staged %d paths of %d tools; not installed by macOS: %s' % (len(listing), len(used), ' '.join(left)))
