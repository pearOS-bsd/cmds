#!/usr/bin/env python3
"""Per-command status table (Markdown) from a build and the differential reports.
  status-table.py OUT mac-report.json|- pearos-report.json|- cases...
A case counts for every command its line runs (first word of each part). BSD-2-Clause."""
import glob, json, os, re, sys
out, mac, pear, cases = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:]
lines = []
for f in cases:
    for l in open(f):
        l = l.rstrip('\n')
        if l.strip() and not l.lstrip().startswith('#'):
            lines.append(l.split(' | ', 1)[1] if l.startswith('stdin:') else l)
paths = {}
for l in open(out + '/root.list'):
    p = l.split('\t')[0]
    if re.match(r'/(usr/)?s?bin/|/usr/libexec/', p): paths.setdefault(os.path.basename(p), p)
def words(line):
    return {os.path.basename(m) for m in re.findall(r'(?:^|[;|&]\s*|\$\(|\bxargs (?:-\S+ )*)\s*([A-Za-z0-9_.\[/-]+)', line)}
def fails(rep):
    return None if rep == '-' else {c['case'] for c in json.load(open(rep))['cases'] if c['status'] != 'PASS'}
fm, fp = fails(mac), fails(pear)
def score(n, f):
    mine = [l for l in lines if n in words(l)]
    if f is None or not mine: return '-'
    return '%d/%d' % (sum(l not in f for l in mine), len(mine))
rows = []
seen = set()
for f in sorted(glob.glob(out + '/*/status.tsv')):
    repo = os.path.basename(os.path.dirname(f))
    for t in (l.rstrip('\n').split('\t') for l in open(f)):
        name, st, msg = t[0], t[1], t[2]
        if st == 'SKIP': continue
        n = msg if st == 'OK' else name
        if st == 'OK' and n not in paths: continue
        m = re.search(r"'([^']+)' file not found|(library|framework) '[^']+' not found", msg)
        note = '' if st == 'OK' else ('needs ' + (m.group(1) or m.group(0)) if m else 'does not compile against the SDK')
        rows.append((n, paths.get(n, '-'), repo, 'built' if st == 'OK' else 'not built', score(n, fm) if st == 'OK' else '-', score(n, fp) if st == 'OK' else '-', note)); seen.add(n)
for n, p in sorted(paths.items()):
    if n not in seen and score(n, fm) != '-': rows.append((n, p, '(script or second name)', 'built', score(n, fm), score(n, fp), ''))
print('| command | path | project | build | same as macOS, on macOS | same, on pearOS | note |')
print('|---|---|---|---|---|---|---|')
for r in sorted(rows): print('| ' + ' | '.join(r) + ' |')
b = sum(r[3] == 'built' for r in rows)
print('\n%d built, %d not built.' % (b, len(rows) - b))
