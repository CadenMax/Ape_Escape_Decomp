#include "ctx.h"

typedef struct Entry_800E6A20 {
    u8 pad[0x9A];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    u8 pad2[0xE4 - 0xA0];
} Entry_800E6A20;

typedef struct Vec3s32 {
    s32 x;
    s32 y;
    s32 z;
} Vec3s32;

extern s8 D_800E7870[];
extern Entry_800E6A20 D_800E6A20_zako[];

s32 func_80052D24(s32 arg0, Vec3s32 *arg1) {
    s32 idx;

    idx = D_800E7870[arg0];
    if (idx == -1) {
        return 0;
    }
    arg1->x = D_800E6A20_zako[idx].unk9A;
    arg1->y = D_800E6A20_zako[idx].unk9C;
    arg1->z = D_800E6A20_zako[idx].unk9E;
    return 1;
}
