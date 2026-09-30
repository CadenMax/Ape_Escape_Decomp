#include "ctx.h"
#include "zako.h"

typedef struct Vec8 {
    s16 vx, vy, vz, pad;
} Vec8;

extern void func_800A3820(void *, s32, s32);
extern void Items_Drop_80083B78(s32, void *, s32, s32);
extern s8 D_800AF3E0[][4];

void Zako_DropItems_8005218C(Zako *arg0) {
    Vec8 sp10;
    Vec8 sp18;
    s32 i;
    s32 d;
    s32 end;
    s32 three;

    func_800A3820(&sp18, 0, 8);
    sp18.vx = arg0->posX;
    sp18.vy = arg0->posY - 0x32;
    sp18.vz = arg0->posZ;
    sp10 = sp18;
    if (arg0->drops == 0x63) {
        return;
    }
    for (i = 0; i < 4; i++) {
        d = D_800AF3E0[arg0->drops][i];
        end = -1;
        three = 3;
        if (d == end) {
            return;
        }
        if (d != 0) {
            Items_Drop_80083B78(d, &sp10, 3, 0);
            if (d == three) {
                Items_Drop_80083B78(3, &sp10, 3, 0);
            }
        } else {
            Items_Drop_80083B78(3, &sp10, 3, 1);
        }
    }
}
