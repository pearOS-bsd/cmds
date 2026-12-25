# cmds

Apple's open source terminal tools, built as Mach-O for pearOS from Apple's own sources, laid out at the paths macOS has them, and compared with the
Mac's tools: the same command line runs against Apple's and against ours and exit status, stdout, stderr and the file tree afterwards are diffed.

Projects in `upstream/` (unmodified, see `PROVENANCE.md`): `shell_cmds`, `file_cmds`, `text_cmds`, `system_cmds`, `adv_cmds`, `network_cmds`,
`diskdev_cmds`, `basic_cmds`, `misc_cmds`, `developer_cmds`, `patch_cmds` (diff, cmp, patch), `awk`, `less`, `libarchive` (tar, cpio), `cctools` (strip), `man` (man, manpath, apropos, whatis), `bash` (3.2, GPL),
`zsh` (5.9), and `xnu-headers` and `headers` (private headers the tools include).

## Build (on macOS with the Command Line Tools; no Xcode)
    for r in shell_cmds file_cmds text_cmds system_cmds adv_cmds network_cmds diskdev_cmds basic_cmds misc_cmds developer_cmds bash patch_cmds awk less libarchive cctools; do
        python3 tools/build.py $r --out out
    done
    sh tools/build-zsh.sh out
    python3 tools/stage.py                 # out/root (the Mac's paths) and out/root.list
    cp upstream/bash/bash-3.2/COPYING out/COPYING.bash

The image takes that tree: `APPLE_CMDS=/path/to/out sh build.sh` in `pearOS-bsd/iso`. CI publishes it as the `apple-cmds` artifact.

## Compare
    sudo python3 tests/difftest.py --ours out/root/bin,out/root/usr/bin,out/root/sbin,out/root/usr/sbin tests/cases/*.txt      # on macOS
    sudo python3 tests/difftest.py --ours ... --record golden.json tests/cases/*.txt                                          # on macOS
    sh tests/pearos-replay.sh DIR          # on pearOS, DIR with out/root, golden.json and tests/
`tests/show.py report.json` prints the differences. `tests/known-diffs.txt` lists the cases CI accepts, `tests/built.txt` the tools that must build.

## Status
Per command: `development/APPLE-CMDS.md` in `pearOS-bsd/docs`.

Own files are BSD-2-Clause; `upstream/` keeps its licences (APSL 2.0, BSD, zsh, and GPL for bash).
