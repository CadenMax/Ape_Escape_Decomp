#include "ctx.h"

typedef struct Unk801426D4 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s8 pad[0x18];
    s16 unk24;
    s16 unk26;
    s16 unk28;
} Unk801426D4;

typedef struct UnkArg1 {
    s16 unk0;
    s16 unk2;
} UnkArg1;

extern s32 D_800EC2C4;
extern s32 D_800EC2C8;
extern s32 D_800EC2CC;

s32 Gimmick_PlayerNearBase_801426D4(Unk801426D4 *arg0, UnkArg1 *arg1) {
    s32 z = arg0->unk28;
    s32 rz = arg1->unk2;
    s32 tz = D_800EC2CC - z;

    if (tz >= 0 ? (tz < rz) : (z - D_800EC2CC < rz)) {
        s32 x = arg0->unk24;
        s32 rx = arg1->unk0;
        s32 tx = D_800EC2C4 - x;

        if (tx >= 0 ? (tx < rx) : (x - D_800EC2C4 < rx)) {
            s32 y = arg0->unk26;
            s32 h = arg0->unk8;

            if (D_800EC2C8 < y + h && y - h < D_800EC2C8) {
                return 1;
            }
        }
    }
    return 0;
}
