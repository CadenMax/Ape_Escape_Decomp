#include "ctx.h"

typedef struct Thing {
    u8 pad[0x24];
    s16 x;
    s16 pad26;
    s16 y;
    s16 pad2A;
    s16 z;
} Thing;

typedef struct Thing2 {
    u8 pad[0x28];
    s16 unk28;
} Thing2;

extern void func_800A3820(void *, int, int);
extern void func_8013DF6C(SVECTOR *, SVECTOR *, s16);
extern u16 D_800AE9D0;

void func_8013F1F8(Thing *arg0, Thing2 *arg1) {
    SVECTOR sp10;
    SVECTOR sp18;
    SVECTOR sp20;

    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    if (((D_800AE9D0 >> 8) & 3) == 0) {
        func_800A3820(&sp18, 0, 8);
        sp18.vx = arg0->x;
        sp18.vy = arg0->y;
        sp18.vz = arg0->z;
        sp10 = sp18;
        func_800A3820(&sp20, 0, 8);
        D_800AE9D0 = D_800AE9D0 * 5 + 1;
        sp20.vx = ((D_800AE9D0 >> 8) & 0xF) - 7;
        D_800AE9D0 = D_800AE9D0 * 5 + 1;
        sp20.vy = ((D_800AE9D0 >> 8) & 0x1F) - 0x10;
        D_800AE9D0 = D_800AE9D0 * 5 + 1;
        sp20.vz = ((D_800AE9D0 >> 8) & 0xF) - 7;
        sp18 = sp20;
        func_8013DF6C(&sp10, &sp18, arg1->unk28);
    }
}
