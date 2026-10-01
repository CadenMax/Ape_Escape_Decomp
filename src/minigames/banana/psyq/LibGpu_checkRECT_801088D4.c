#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} RECT16;

typedef struct {
    u8 version;                         // GPU type from LibGpu_reset (ResetGraph GEnv.version)
    u8 que;                             // queue mode (ResetGraph / SetGraphQueue GEnv.que)
    u8 debug;
    u8 pad3;
    s16 w;
    s16 h;
} GEnv;

extern GEnv D_80116448_gpuEnv;
extern s32 (*D_80116444_gpuPrintf)(char *, ...);
extern char D_80100384_badRectFmt[];
extern char D_80100390_rectFmt[];
extern char D_801003A4_funcNameFmt[];

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_3E4 (0x80028754): checks a RECT against the VRAM size and prints '%s:bad RECT' in debug mode.
void LibGpu_checkRECT_801088D4(char *s, RECT16 *r) {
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
