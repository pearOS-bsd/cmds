#!/bin/sh
# Regenerate generated/<repo>/*.c|h from the yacc grammars with byacc (public domain).
set -e
cd "$(dirname "$0")/.."
for f in shell_cmds/expr/expr shell_cmds/find/getdate adv_cmds/genwrap/genwrap adv_cmds/localedef/parser; do
  r=${f%%/*}; n=$(basename $f); mkdir -p generated/$r
  (cd generated/$r && byacc -d -o $n.c ../../upstream/$f.y)
done
