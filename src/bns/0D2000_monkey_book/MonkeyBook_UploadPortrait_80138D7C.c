#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} TRect;

extern u32 *D_80139478_monkeyData;
extern char D_80138EDC_strTimPmode[];

extern void func_8002AE38(TRect *rect, u32 *data);
extern void func_800A3800(char *fmt, u32 arg);
extern void func_800286EC(s32 arg);

s32 MonkeyBook_UploadPortrait_80138D7C(void) {
    TRect rect1;
    TRect rect2;
    u32 *p;
    u32 type;

    rect2.x = 0x1C0;
    rect2.y = 0xFD;
    rect2.w = 0x100;
    rect2.h = 1;
    rect1.x = 0x240;
    rect1.y = 0;
    rect1.w = 0x40;
    rect1.h = 0x80;

    p = D_80139478_monkeyData;
    if (*p == 0x10) {
        p++;
        type = *p & 0xF;
        switch (type) {
        case 2:
            func_8002AE38(&rect1, p + 4);
            break;
        case 8:
        case 9:
            p++;
            func_8002AE38(&rect2, p + 3);
            p += (*p >> 2);
            func_8002AE38(&rect1, p + 3);
            break;
        default:
            func_800A3800(D_80138EDC_strTimPmode, *p);
            break;
        }
    }
    func_800286EC(0);
    return 0;
}
