#!/usr/bin/env python3
"""Run the same command line against Apple's tools and against ours; diff.

For every case (one shell line, tools looked up through PATH) the line runs
twice in a fresh copy of a fixed fixture tree: once with the system PATH
(Apple's tools), once with our build directories in front of it.  Compared:
exit status, stdout, stderr and the state of the fixture tree afterwards.

  difftest.py --ours out/shell_cmds[,out/file_cmds] cases/shell_cmds.txt ...
  difftest.py --ours out/file_cmds --usage ls,cp,mv       (bad-option probe)

Where Apple's tools do not exist (pearOS) the comparison goes through a file:
  difftest.py --ours DIRS --record golden.json CASES...   on macOS, as root
  difftest.py --ours DIRS --golden golden.json --shell DIR/sh CASES...
--golden puts ONLY our directories in PATH, so nothing native can answer.

Case file: one line per case; '#' comment; 'stdin:FILE | line' feeds a fixture
file on stdin.  Runs on macOS (the reference).  BSD-2-Clause.
"""
import argparse, hashlib, json, os, re, shutil, subprocess, sys, tempfile, time

def fixture(root):
    os.makedirs(root)
    def w(p, data, mode=None, t=1577836800):
        p = os.path.join(root, p); os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'wb') as f: f.write(data)
        if mode is not None: os.chmod(p, mode)
        os.utime(p, (t, t))
    words = ['pear', 'apple', 'fig', 'banana', 'cherry', 'apple', 'date', 'fig', 'Elder', 'grape', 'pear', 'kiwi']
    w('words.txt', ('\n'.join(words) + '\n').encode())
    w('nums.txt', ('\n'.join(str(x) for x in [10, 9, 100, 1, 25, 3, 3, 77, -4, 0]) + '\n').encode())
    w('lines.txt', ''.join('line %02d the quick brown fox jumps\n' % i for i in range(1, 21)).encode())
    w('big.txt', ''.join('row %04d %s\n' % (i, 'x' * (i % 17)) for i in range(1, 301)).encode())
    w('csv.txt', b'a,b,c\n1,2,3\n4,5,6\nx,y,z\n')
    w('tabs.txt', b'one\ttwo\tthree\n\tindented\tline\nfoo   bar\tbaz\n')
    w('join1.txt', b'1 alpha\n2 beta\n3 gamma\n5 epsilon\n')
    w('join2.txt', b'1 one\n3 three\n4 four\n5 five\n')
    w('noeol.txt', b'no newline at end')
    w('empty.txt', b'')
    w('long.txt', (b'word ' * 60) + b'\n')
    w('utf8.txt', 'café naïve über\n'.encode())
    w('ed.txt', b'alpha\nbeta\ngamma\n')
    w('sed.txt', b'hello world\nfoo bar\nhello again\n')
    w('bin.dat', bytes((i * 37 + 11) % 256 for i in range(1000)))
    w('a/one.c', b'int main(void){return 0;}\n', 0o644)
    w('a/two.h', b'#define X 1\n', 0o644)
    w('a/sub/deep.txt', b'deep file\n')
    w('a/sub/more/leaf.txt', b'leaf\n')
    w('b/x.sh', b'#!/bin/sh\necho hi\n', 0o755)
    w('b/priv', b'secret\n', 0o600)
    w('sp ace/file name.txt', b'with spaces\n')
    w('.hidden', b'h\n')
    os.makedirs(os.path.join(root, 'empty'), exist_ok=True)
    os.symlink('words.txt', os.path.join(root, 'link'))
    os.symlink('nonexistent', os.path.join(root, 'dangling'))
    os.link(os.path.join(root, 'nums.txt'), os.path.join(root, 'hard.txt'))
    for d in ('a', 'a/sub', 'a/sub/more', 'b', 'sp ace', 'empty', '.'):
        os.utime(os.path.join(root, d), (1577836800, 1577836800))

def state(root):
    out = []
    for dp, dn, fn in os.walk(root):
        dn.sort()
        for n in sorted(fn + dn):
            p = os.path.join(dp, n); rel = os.path.relpath(p, root)
            try: st = os.lstat(p)
            except OSError: continue
            h = ''
            if os.path.islink(p): h = 'L:' + os.readlink(p)
            elif os.path.isfile(p):
                try: h = hashlib.sha1(open(p, 'rb').read()).hexdigest()[:12]
                except OSError: h = '?'
            out.append('%s %o %d %s %s %s' % (rel, st.st_mode, st.st_size if os.path.isfile(p) else 0, h, (int(st.st_mtime) if st.st_mtime < 1.7e9 else 'NOW') if not os.path.isdir(p) else 0, st.st_nlink if not os.path.isdir(p) else 0))  # directory link counts are the file system's (APFS counts entries, UFS subdirectories)
    return '\n'.join(out)

# /bin/sh on macOS is bash: echo printf test [ pwd kill true false are builtins there, so
# a plain line would never reach the files in /bin.  Both sides run these through env.
BUILTIN = re.compile(r'(^|[;&|(]\s*|&&\s*|\|\|\s*)(echo|printf|test|\[|pwd|kill|true|false)(?=\s|$)')
def externalize(line):
    return BUILTIN.sub(lambda m: m.group(1) + 'env ' + m.group(2), line)

def run(line, root, path, work, stdin_file, timeout, shell='/bin/sh'):
    line = externalize(line)
    fx = os.path.join(work, 'fx')
    if os.path.exists(fx): subprocess.run(['/bin/rm', '-rf', fx])
    subprocess.run(['/bin/cp', '-Rp', root, fx], check=True)
    env = {'PATH': path, 'TZ': 'UTC', 'LC_ALL': 'C', 'HOME': fx, 'TERM': 'dumb', 'USER': os.environ.get('USER', 'u')}
    sin = open(os.path.join(fx, stdin_file), 'rb') if stdin_file else subprocess.DEVNULL
    try:
        r = subprocess.run([shell, '-c', line], cwd=fx, env=env, stdin=sin, capture_output=True, timeout=timeout)
        rc, so, se = r.returncode, r.stdout, r.stderr
    except subprocess.TimeoutExpired as e:
        rc, so, se = 'TIMEOUT', e.stdout or b'', e.stderr or b''
    def norm(b):
        t = b.decode('latin1').replace(fx, '@FIX@')
        # dd prints elapsed time and rate
        return re.sub(r'in [0-9.e+-]+ secs? \([0-9]+ bytes/sec\)', 'in T secs (R bytes/sec)', t)
    res = {'rc': rc, 'out': norm(so), 'err': norm(se),
           'state': state(fx).replace(fx, '@FIX@')}
    return res

def canon(res, prefix):
    """What depends on the file system or the machine, not on the command: directory sizes and block totals (APFS against UFS), times
    of day of the run, the shell's own path, the directory our tools were staged in."""
    out = dict(res)
    for k in ('out', 'err'):
        t = out[k]
        if prefix: t = t.replace(prefix, '')
        t = re.sub(r'(?m)^(\s*)\d+ (d[rwxsStT-]{9})', r'\1B \2', t)
        t = re.sub(r'(?m)^((?:B )?\s*d[rwxsStT@+-]{9,10}\s+)\d+(\s+\S+\s+\S+(?:\s+-)?\s+)[0-9.]+[BKMG]?\b', r'\1N\2S', t)
        t = re.sub(r'(?m)^total \d+$', 'total N', t)
        t = re.sub(r'\b[A-Z][a-z]{2} [ 0-3]\d \d\d:\d\d(:\d\d \d{4})?(?= )', 'NOW', t)
        t = re.sub(r'(?m)^(?:/bin/|/\S*/bin/)?(?:ba)?sh: ', 'sh: ', t)
        out[k] = t
    return out

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cases', nargs='*'); ap.add_argument('--ours', required=True)
    ap.add_argument('--usage', default=''); ap.add_argument('--work', default='')
    ap.add_argument('--timeout', type=int, default=10); ap.add_argument('--report', default='')
    ap.add_argument('--record', default=''); ap.add_argument('--golden', default='')
    ap.add_argument('--shell', default='/bin/sh')
    a = ap.parse_args()
    gold = {r['case']: r for r in json.load(open(a.golden))} if a.golden else None
    recorded = []
    work = a.work or tempfile.mkdtemp(prefix='difftest.')
    os.makedirs(work, exist_ok=True)
    root = os.path.join(work, 'tree'); shutil.rmtree(root, ignore_errors=True); fixture(root)
    ours = [os.path.abspath(x) for x in a.ours.split(',')]
    sysp = '/bin:/usr/bin:/sbin:/usr/sbin'
    ourp = ':'.join(ours) + ':' + sysp
    cases = []
    for f in a.cases:
        for ln in open(f):
            ln = ln.rstrip('\n')
            if not ln.strip() or ln.lstrip().startswith('#'): continue
            sf = None
            if ln.startswith('stdin:'):
                sf, ln = ln[6:].split(' | ', 1)
            cases.append((os.path.basename(f), ln, sf))
    for t in [x for x in a.usage.split(',') if x]:
        cases.append(('usage', '%s --no-such-option-xyz' % t, None))
        cases.append(('usage', '%s -@ </dev/null' % t, None))
    fails = 0; rep = []
    for src, line, sf in cases:
        if a.record:
            rs = run(line, root, sysp, work, sf, a.timeout)
            recorded.append(dict(rs, case=line)); continue
        if gold is None:
            ro = run(line, root, ourp, work, sf, a.timeout, a.shell)
            rs = run(line, root, sysp, work, sf, a.timeout)
        else:
            if line not in gold: print('NOGOLD %s' % line); fails += 1; continue
            ro = run(line, root, ':'.join(ours), work, sf, a.timeout, a.shell)
            prefix = ours[0].rsplit('/bin', 1)[0]
            rs = canon(gold[line], ''); ro = canon(ro, prefix)
        diffs = [k for k in ('rc', 'out', 'err', 'state') if rs[k] != ro[k]]
        status = 'PASS' if not diffs else 'FAIL'
        if diffs: fails += 1
        print('%s [%s] %s%s' % (status, src, line, '' if not diffs else '  <- ' + ','.join(diffs)), flush=True)
        rep.append({'case': line, 'src': src, 'status': status, 'diff': diffs,
                    'apple': rs if diffs else None, 'ours': ro if diffs else None})
    if a.record:
        json.dump(recorded, open(a.record, 'w'), indent=0)
        print('recorded %d cases' % len(recorded)); return
    if gold is not None:
        print('SUMMARY cases=%d fail=%d' % (len(cases), fails))
        if a.report: json.dump({'cases': rep}, open(a.report, 'w'), indent=1)
        sys.exit(1 if fails else 0)
    # prove the override: which file does each first word resolve to under our PATH
    seen = {}
    for src, line, sf in cases:
        w = line.split()[0]
        if w not in seen and '=' not in w:
            r = subprocess.run(['/bin/sh', '-c', 'command -v ' + w], env={'PATH': ourp}, capture_output=True, text=True)
            seen[w] = r.stdout.strip()
    inours = sum(1 for v in seen.values() if any(v.startswith(o + '/') for o in ours))
    print('SUMMARY cases=%d fail=%d tools=%d resolved_to_ours=%d' % (len(cases), fails, len(seen), inours))
    if a.report: json.dump({'cases': rep, 'resolved': seen}, open(a.report, 'w'), indent=1)
    sys.exit(1 if fails else 0)
main()
