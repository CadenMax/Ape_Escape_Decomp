#include "ctx.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 pad0C[0x14];
    s16 unk20;
    s16 unk22;
} Struct80141168;

typedef struct {
    u8 pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} ObjDE98;

extern Struct80141168 D_80141168;
extern u8 D_800E78A5;
extern void func_800590EC(Struct80141168 *, s16, s16);

void func_8013DE98(ObjDE98 *arg0) {
    D_80141168.x = arg0->unk24 + ((arg0->unk60 * 115) >> 10);
    D_80141168.y = arg0->unk28 - 0x104;
    D_80141168.z = arg0->unk2C + ((arg0->unk64 * 115) >> 10);
    if (D_800E78A5 >= 2) {
        func_800590EC(&D_80141168, D_80141168.unk20, D_80141168.unk22);
    }
}
