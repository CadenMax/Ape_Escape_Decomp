# `MINIGAME/MINI3/MINI3.EXE` — banana timing game (not started)

104,448 bytes at LBA 31823. Proper PS-EXE header: loads at **0x80100000**, entry
**0x801075F4**, `.text` 0x19000 (25,600 instruction words), ≈350 functions
(`jr $ra` count) — the smallest and easiest image on the disc. Assets are
`BANANA.DAT`/`BANANA.TMS` plus `HEAD/BODY/PONPON/LEFT/RIGHT.TIM`; its debug
strings (`LEFT MOVE: %2s`, `TIMING: %2d`, `PHASE: %2d`, `POINT LAST: %3d`) are
still in the retail build.

Its PS-EXE header region says `Sony Computer Entertainment Inc. for Japan area`
while MINI1/MINI2 say Europe — this overlay went out unchanged from the Japanese
master.

Carries the `Library Programs (c) 1993-1997` banner, so it links the same Psy-Q
SDK 4.5 already fully resolved for the main EXE — `psyq-match` should name a
comparable share of it for free.

Nothing is dumped or built yet: `ape.py` still assumes one image (one `orig/`,
one `asm/800.s`, one address range). That generalisation is the prerequisite,
not the load address, which is already known from the header.
