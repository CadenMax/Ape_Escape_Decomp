#include "ctx.h"

typedef struct {
    u8 pad[0xF0];
} Pad;

extern s32 D_80118C54;
extern s32 D_80118C50;
extern s32 D_80118C38;
extern s32 D_8011CAF0[];
extern s32 D_8011CAF4[];
extern Pad *D_80118C34_padPorts;
extern void (*D_80118C04)(Pad *);

s32 PadEnableCom_80112244(s32 arg0) {
    u32 cur;
    s32 hi;
    s32 lo;

    hi = D_80118C54 << 1;
    lo = D_80118C50 == 0;
    cur = hi | lo;
    if (cur == arg0) {
        return cur;
    }
    D_80118C38 = 0;
    if (arg0 & 1) {
        D_80118C50 = 0;
        if (D_8011CAF0[0] >= 0x96) {
            D_80118C04(D_80118C34_padPorts);
        }
        D_8011CAF0[0] = 0;
    } else {
        D_80118C50 = 1;
    }
    if (arg0 & 2) {
        D_80118C54 = 1;
        if (D_8011CAF4[0] >= 0x96) {
            D_80118C04(D_80118C34_padPorts + 1);
        }
        D_8011CAF4[0] = 0;
    } else {
        D_80118C54 = 0;
    }
    D_80118C38 = 1;
    return cur;
}
