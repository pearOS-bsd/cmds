# cmds

Apple's open-source terminal tools, built as Mach-O for pearOS from the real
Apple sources, with a harness that runs the same command line against Apple's
tool and against ours and diffs exit status, stdout, stderr and the file tree
afterwards.

Projects (all in `upstream/`, pristine, see `PROVENANCE.md`): `shell_cmds`,
`file_cmds`, `system_cmds`, `text_cmds`, `network_cmds`, `adv_cmds`, `diskdev_cmds`.

## Layout
- `manifest/<repo>.json`: targets, sources, defines, libs, read from Apple's Xcode projects (`tools/gen-manifest.py`, needs `pip install pbxproj`).
- `tools/build.py <repo>`: builds every tool with clang, no Xcode (reads xcconfig, resolves sources, header directories of the project).
- `include/`: headers Apple's SDK does not ship (private/xnu/libutil/libxo/xz/libinfo, with provenance below), and four tiny own declaration headers (`md5.h`, `sha.h`: the libmd API that libSystem exports).
- `generated/`: yacc output made once with byacc (public domain) from Apple's grammars (`tools/gen-parsers.sh`).
- `tests/difftest.py` + `tests/cases/*.txt`: the diff harness and its cases.

## Use
    python3 tools/build.py file_cmds --out out
    python3 tests/difftest.py --ours out/file_cmds tests/cases/file_cmds.txt

The harness puts our directory first in `PATH` (nothing under `/System` or `/bin` is touched), so
the same unmodified command line resolves to ours; the report lists, per tool, which file it resolved to.
`/bin/sh` on macOS is bash, whose builtins (`echo printf test [ pwd kill true false`) hide `/bin/*`;
both sides run these through `env`.

## Status (macOS 26.7.2 x86_64 VM, Apple clang 21)
Built from Apple source: shell_cmds 48/52 targets, file_cmds 24/31, system_cmds 31/53, text_cmds 34/36, adv_cmds 10/27 (17 of the failing ones are test helpers or need generated sources), diskdev_cmds 14/22, network_cmds 2/14.
Diffed against Apple's: 772 cases over about 80 tools, 0 differences (shell 139, file 288, text 345).
Not built yet and why (each is a missing private header or private library, not a source problem):
`sh` (needs the mksyntax/mknodes generator step), `su`/`nohup`/`shutdown`/`reboot` (rootless.h, vproc_priv.h, kextmanager.h), `gzip`/`install`/`mtree`/`ipcs`, most of network_cmds (private xnu socket options), ps/pkill (persona and os/assumes dependencies), several system_cmds that use kernel-private headers.
Nothing of this has run on pearOS itself yet: the binaries link against Apple's `libSystem` on the Mac; running them on FreeBSD+darwinator depends on libsystem/dyld.

## Include provenance
`include/libutil.h`, `mntopts.h`: apple-oss-distributions/libutil (APSL 2.0). `include/membershipPriv.h`: apple-oss-distributions/Libinfo (APSL 2.0). `include/System/sys/*`, `include/sys/*`, `include/net*`, `include/System/i386/*`, `include/vm_statistics.h`: apple-oss-distributions/xnu (APSL 2.0). `include/os/assumes.h`, `stack_logging.h`, `libproc_private.h`, `msgcat.h`: from Libc, libmalloc and xnu-libsyscall copies in pearOS-bsd/libsystem (APSL 2.0). `include/libxo/xo.h`: Juniper/libxo (BSD-2-Clause). `include/lzma.h`, `include/lzma/`: tukaani-project/xz (0BSD). Pristine files; none edited.
