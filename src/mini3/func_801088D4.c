#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} RECT16;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 debug;
    u8 pad3;
    s16 w;
    s16 h;
} GEnv;

extern GEnv D_80116448;
extern s32 (*D_80116444)(char *, ...);
extern char D_80100384[];
extern char D_80100390[];
extern char D_801003A4[];

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_3E4 (0x80028754): checks a RECT against the VRAM size and prints '%s:bad RECT' in debug mode.
void func_801088D4(char *s, RECT16 *r) {
    switch (D_80116448.debug) {
    case 1:
        if (r->w > D_80116448.w || r->w + r->x > D_80116448.w ||
            r->y > D_80116448.h || r->y + r->h > D_80116448.h ||
            r->w <= 0 || r->x < 0 || r->y < 0 || r->h <= 0) {
            D_80116444(D_80100384, s);
            D_80116444(D_80100390, r->x, r->y, r->w, r->h);
        }
        break;
    case 2:
        D_80116444(D_801003A4, s);
        D_80116444(D_80100390, r->x, r->y, r->w, r->h);
        break;
    }
}
