#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 unk7;
} Struct800F4F50;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} UnkVec;

extern Struct800F4F50 D_800F4F50[8];
extern u16 D_800AE9D0;

// // Places a ring at a point in every free slot of D_800F4F50 (life 12-15). Called by func_8006C018, func_8006BA8C and bns func_80140D4C.
void func_8006EF68(UnkVec *arg0) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        if (D_800F4F50[i].unk6 == 0) {
            D_800AE9D0 = (D_800AE9D0 * 5) + 1;
            D_800F4F50[i].unk6 = ((D_800AE9D0 >> 8) & 3) + 12;
            D_800F4F50[i].unk0 = arg0->unk0;
            D_800F4F50[i].unk2 = arg0->unk2;
            D_800F4F50[i].unk4 = arg0->unk4;
            return;
        }
    }
}
