# `MINIGAME/MINI2/MINI2.EXE` — boxing (not started)

223,232 bytes at LBA 31630. Proper PS-EXE header: loads at **0x80100000**, entry
**0x80100C84**, `.text` 0x36000 (55,296 instruction words), ≈561 functions
(`jr $ra` count). Loads `BXHEAD/BXLOAD/BXTIM/BXSND/BXSNDF/BXFIX.BIN` and the
1.2 MB `BXSARU.BIN` (*saru* = monkey) from `\MINIGAME\MINI2\`.

Carries the `Library Programs (c) 1993-1997` banner, so it links the same Psy-Q
SDK 4.5 already fully resolved for the main EXE — `psyq-match` should name a
comparable share of it for free.

Nothing is dumped or built yet: `ape.py` still assumes one image (one `orig/`,
one `asm/800.s`, one address range). That generalisation is the prerequisite,
not the load address, which is already known from the header.
