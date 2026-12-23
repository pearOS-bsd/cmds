#!/bin/sh
# zsh as Apple builds it (upstream/zsh/Makefile: configure flags, /private/etc files); no Xcode, no CoreOS makefiles.
# build-zsh.sh [OUT]   ->  OUT/zsh/root/{bin/zsh,usr/lib/zsh,usr/share/zsh,private/etc}
# Difference from Apple's: no --enable-pcre (the SDK has no pcre-config).  BSD-2-Clause.
set -e
here=$(cd "$(dirname "$0")/.." && pwd)
out=$(mkdir -p "${1:-out}/zsh" && cd "${1:-out}/zsh" && pwd)
rm -rf "$out/obj" "$out/root"
cp -R "$here/upstream/zsh/zsh" "$out/obj"
cd "$out/obj"
# keep make from running autoconf again
touch aclocal.m4; touch configure config.h.in stamp-h.in
CFLAGS="-O2 -w -no-cpp-precomp -Wno-implicit-function-declaration -Wno-implicit-int" CPPFLAGS="-DUSE_GETCWD -idirafter $here/include" \
./configure --prefix=/usr --bindir=/bin --sysconfdir=/etc --with-tcsetpgrp --enable-multibyte --enable-unicode9 --enable-max-function-depth=700 >configure.log 2>&1
make -j8 >make.log 2>&1
make DESTDIR="$out/root" install.bin install.modules install.fns >install.log 2>&1
mkdir -p "$out/root/private/etc"
cp "$here/upstream/zsh/zprofile" "$here/upstream/zsh/zshrc" "$out/root/private/etc/"
rm -f "$out/root/bin/zsh-5.9"
ls "$out/root/bin"
