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

extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2C8_playerPosY;
extern s32 D_800EC2CC_playerPosZ;

s32 Gimmick_PlayerNearBase_801426D4(Unk801426D4 *arg0, UnkArg1 *arg1) {
    s32 z = arg0->unk28;
    s32 rz = arg1->unk2;
    s32 tz = D_800EC2CC_playerPosZ - z;

    if (tz >= 0 ? (tz < rz) : (z - D_800EC2CC_playerPosZ < rz)) {
        s32 x = arg0->unk24;
        s32 rx = arg1->unk0;
        s32 tx = D_800EC2C4_playerPosX - x;

        if (tx >= 0 ? (tx < rx) : (x - D_800EC2C4_playerPosX < rx)) {
            s32 y = arg0->unk26;
            s32 h = arg0->unk8;

            if (D_800EC2C8_playerPosY < y + h && y - h < D_800EC2C8_playerPosY) {
                return 1;
            }
        }
    }
    return 0;
}
