#!/usr/bin/env python3
"""show.py report.json [substring...]: expected (macOS) against got, for the failed cases whose line contains one of the words. BSD-2-Clause."""
import json, sys, difflib
for c in json.load(open(sys.argv[1]))['cases']:
    if c['status'] == 'PASS' or (sys.argv[2:] and not any(c['case'].startswith(w) for w in sys.argv[2:])): continue
    print('=== ' + c['case'])
    for k in c['diff']:
        a, b = str(c['apple'][k]), str(c['ours'][k])
        d = [l for l in difflib.unified_diff(a.splitlines(), b.splitlines(), 'mac', 'pear', lineterm='', n=0)][2:]
        print(' %s: %s' % (k, '\n    '.join(x[:150] for x in d[:8])))
