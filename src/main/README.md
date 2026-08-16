# `SCES_015.64` — main executable

One C file per matched function (`func_XXXXXXXX.c`, or a renamed symbol keeping
its `_XXXXXXXX` address suffix). Ground truth is `asm/800.s`; `build.sh` links
these against it and verifies the result is byte-identical to `orig/SCES_015.64`.

This is the only image the build currently produces. The sibling directories
hold the overlays, which are not built yet — see `tools/images.json` and the
progress section of the top-level README.
