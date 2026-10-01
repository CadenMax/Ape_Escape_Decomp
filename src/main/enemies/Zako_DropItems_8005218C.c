#include "ctx.h"
#include "zako.h"

typedef struct Vec8 {
    s16 vx, vy, vz, pad;
} Vec8;

extern void func_800A3820(void *, s32, s32);
extern void Items_Drop_80083B78(s32, void *, s32, s32);
extern s8 D_800AF3E0_zakoDropTables[][4];

void Zako_DropItems_8005218C(Zako *z) {
    Vec8 pos;
    Vec8 v;
    s32 i;
    s32 item;
    s32 end;
    s32 three;

    func_800A3820(&v, 0, 8);
    v.vx = z->posX;
    v.vy = z->posY - 0x32;
    v.vz = z->posZ;
    pos = v;
    if (z->drops == 0x63) {
        return;
    }
    for (i = 0; i < 4; i++) {
        item = D_800AF3E0_zakoDropTables[z->drops][i];
        end = -1;
        three = 3;
        if (item == end) {
            return;
        }
        if (item != 0) {
            Items_Drop_80083B78(item, &pos, 3, 0);
            if (item == three) {
                Items_Drop_80083B78(3, &pos, 3, 0);
            }
        } else {
            Items_Drop_80083B78(3, &pos, 3, 1);
        }
    }
}
