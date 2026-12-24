#!/bin/sh
# On pearOS: replay the cases against the results recorded on macOS.  $1 = directory with out/root, golden.json and tests/
cd "$1" || exit 1
R=$1/out/root
env PATH=/bin:/usr/bin:/usr/local/bin timeout 1200 python3 tests/difftest.py --ours $R/bin,$R/usr/bin,$R/sbin,$R/usr/sbin --golden golden.json \
    --shell $R/bin/bash --work /var/tmp/applecmds-dt --report report.json tests/cases/shell_cmds.txt tests/cases/file_cmds.txt tests/cases/text_cmds.txt tests/cases/meta.txt tests/cases/more.txt > run.log 2>&1
rc=$?
grep -E '^(FAIL|NOGOLD)' run.log
tail -1 run.log
exit $rc
