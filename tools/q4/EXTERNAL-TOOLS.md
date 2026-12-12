# External tools (built locally, 2026-12-12; read and hash/signature-checked before building; nothing self-updates)

| Tool | Source | Check | Built |
|---|---|---|---|
| GNU m4 1.4.19 (build tool for GMP only) | ftp.gnu.org/gnu/m4/m4-1.4.19.tar.xz | sha256 63aede5c6d33b6d9b13511cd0be2cac046f2e70fd0a07aa9573a04a82783af96; good signature, Eric Blake, key 71C2CC22B1C4602927D2F3AAA7A16B4A2527436A (GNU keyring) | m4-build2/src/m4.exe (MinGW; math.h generated through sh because of the command-line limit) |
| GMP 6.3.0 | gmplib.org/download/gmp/gmp-6.3.0.tar.xz | sha256 a3c2b80201b89e68616f4ad30bc66aee4927c3ce50e33929ca819d5c43538898; good signature, Niels Moeller, key 343C2FF0FBEE5EC2EDBEF399F3599FF828C67298 | gmp-install/ (static, C++, no assembly); make check: 199 pass, 1 skip, 0 fail |
| VIPR viprchk (Cheung, Gleixner, Steffy) | github.com/scipopt/vipr, commit 35f6fbf69e2765ebb8a195cf53c04d0d24f7f10c | source read (file reads only; no process, network or writes); viprchk.cpp sha16 9ec54350466f7b2b | vipr-build/viprchk.exe sha16 ffe69e5d38a79149; VIPR examples verify; 3 tampered copies rejected |
