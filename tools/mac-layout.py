#!/usr/bin/env python3
"""On macOS: record where each command of the system lives (manifest/layout.tsv).
Columns: path, mode (octal, with setuid), owner:group, kind (file | link:TARGET | hard:FIRSTPATH).
Only names and file facts are recorded, nothing of Apple's files. BSD-2-Clause."""
import os, stat, pwd, grp
dirs = ['/bin', '/sbin', '/usr/bin', '/usr/sbin', '/usr/libexec']
first = {}
for d in dirs:
    for n in sorted(os.listdir(d)):
        p = os.path.join(d, n)
        st = os.lstat(p)
        if stat.S_ISDIR(st.st_mode): continue
        if stat.S_ISLNK(st.st_mode): kind = 'link:' + os.readlink(p)
        elif (st.st_dev, st.st_ino) in first: kind = 'hard:' + first[(st.st_dev, st.st_ino)]
        else: first[(st.st_dev, st.st_ino)] = p; kind = 'file'
        print('%s\t%o\t%s:%s\t%s' % (p, stat.S_IMODE(st.st_mode), pwd.getpwuid(st.st_uid).pw_name, grp.getgrgid(st.st_gid).gr_name, kind))
