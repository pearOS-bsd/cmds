#!/usr/bin/env python3
"""check-diffs.py report.json KNOWN: fail on a case that differs from Apple's tool and is not listed in KNOWN (one command line per line). BSD-2-Clause."""
import json, sys
known = {l.rstrip('\n') for l in open(sys.argv[2]) if l.strip() and not l.startswith('#')}
bad = [c['case'] for c in json.load(open(sys.argv[1]))['cases'] if c['status'] != 'PASS']
new = [c for c in bad if c not in known]
print('differences %d, of which not known %d' % (len(bad), len(new)))
for c in new: print('new difference:', c)
sys.exit(1 if new else 0)
