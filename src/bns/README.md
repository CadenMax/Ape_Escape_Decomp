# `KKIIDDZZ.BNS` — overlay container (not started)

890,880 bytes at LBA 28854, ~222,700 instruction words, ≈2,349 functions
(`jr $ra` count). Holds the title screen, main menu, options and the FMV player:
`PRESS START BUTTON` / `OPTION` / `CONTINUE` / `1P VIBRATION` live at file offset
0xC4800–0xCF000, the sound-test and debug option menus at 0x9800–0xD000, and
`\DEMO\TITLE.STR;1` in the first module.

**Not a single image — a container.** It starts with a function prologue at byte
0 with no PS-EXE header. 48 of its zero-padding runs end exactly on a 2048-byte
CD sector boundary, so it is ~48 sector-aligned modules (2 KB to 62 KB) that are
loaded independently, each with its own base address. No single load address
works: the best global candidate (0x800C0000) put only 6% of internal `jal`
targets on a function start, against a 1.2% random-chance control.

**Blocked on the module load addresses.** `KKIIDDZZ.HED` indexes `KKIIDDZZ.DAT`
only (1 of 48 module boundaries matched). The way in is the main EXE: the asset
entry point `func_80011CF8` references `\KKIIDDZZ.HED;1`, and the loader that
assigns per-module bases is reachable from there — already-decompilable code in
`src/main/`. Until a base is known per module, nothing here can be linked or
verified.

Sub-directories per module (`mod00/`, `mod01/`, …) should be added once the
bases are recovered; splitting the tree before that would only invent structure.
