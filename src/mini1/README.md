# `MINIGAME/MINI1/MINI1.EXE` — ski racing (not started)

266,240 bytes at LBA 29874. Proper PS-EXE header: loads at **0x80100000**, entry
**0x80101164**, `.text` 0x40800 (66,048 instruction words), ≈535 functions
(`jr $ra` count). Assets alongside it are `CRS1-3.BIN/.GRD` (courses and grids),
`SKI.HD/.BD`, `SKREF/SKFIX/SKLOAD/SKSND/SKTIM.BIN`; its own strings include
`COURSE 1-3`, `1ST GRID`…`5TH GRID`, `Vibration ON 1P`, `Delete Record`.

Carries the `Library Programs (c) 1993-1997` banner, so it links the same Psy-Q
SDK 4.5 already fully resolved for the main EXE — `psyq-match` should name a
comparable share of it for free.

Nothing is dumped or built yet: `ape.py` still assumes one image (one `orig/`,
one `asm/800.s`, one address range). That generalisation is the prerequisite,
not the load address, which is already known from the header.
