#!/usr/bin/env python3
"""check-built.py OUT LIST: fail if a tool of LIST ("repo tool" lines) is not built in OUT. --write makes LIST. BSD-2-Clause."""
import glob, os, sys
out, lst = sys.argv[1], sys.argv[2]
ok = set()
for f in glob.glob(os.path.join(out, '*', 'status.tsv')):
    repo = os.path.basename(os.path.dirname(f))
    ok |= {repo + ' ' + t[0] for t in (l.split('\t') for l in open(f)) if t[1] == 'OK'}
if '--write' in sys.argv:
    open(lst, 'w').write(''.join(x + '\n' for x in sorted(ok))); sys.exit(0)
gone = sorted(set(open(lst).read().split('\n')) - ok - {''})
print('built %d, missing %d' % (len(ok), len(gone)))
for g in gone: print('no longer built:', g)
sys.exit(1 if gone else 0)
