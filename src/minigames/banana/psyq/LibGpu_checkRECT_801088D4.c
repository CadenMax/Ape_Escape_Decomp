// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80116444_gpuPrintf
#include "ctx.h"
#include "libgpu.h"
#include "mini3_libgpu.h"

// Declared as `s32 (*D_80116444_gpuPrintf)(char *, ...)` (mini3_libgpu.h declares `void (*D_80116444_gpuPrintf)()`):
// the shipped code in this file needs it.
extern s32 (*D_80116444_gpuPrintf)(char *, ...);

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
char D_80100384_badRectFmt[] = "%s:bad RECT";
char D_80100390_rectFmt[] = "(%d,%d)-(%d,%d)\n";
char D_801003A4_funcNameFmt[] = "%s:";

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_3E4 (0x80028754): checks a RECT against the VRAM size and prints '%s:bad RECT' in debug mode.
void LibGpu_checkRECT_801088D4(char *s, RECT *r) {
    switch (D_80116448_gpuEnv.debug) {
    case 1:
        if (r->w > D_80116448_gpuEnv.w || r->w + r->x > D_80116448_gpuEnv.w ||
            r->y > D_80116448_gpuEnv.h || r->y + r->h > D_80116448_gpuEnv.h ||
            r->w <= 0 || r->x < 0 || r->y < 0 || r->h <= 0) {
            D_80116444_gpuPrintf(D_80100384_badRectFmt, s);
            D_80116444_gpuPrintf(D_80100390_rectFmt, r->x, r->y, r->w, r->h);
        }
        break;
    case 2:
        D_80116444_gpuPrintf(D_801003A4_funcNameFmt, s);
        D_80116444_gpuPrintf(D_80100390_rectFmt, r->x, r->y, r->w, r->h);
        break;
    }
}
