#include "ctx.h"

typedef struct UnkStruct80066E0C {
    u8 unk0[0x14];
} UnkStruct80066E0C;

typedef struct UnkStruct800EC2A0 {
    u8 unk0[0xA8];
    s32 unkA8;
    s32 unkAC;
    s32 unkB0;
    u8 unkB4[0x2C];
    s32 unkE0;
} UnkStruct800EC2A0;

extern UnkStruct80066E0C D_800EC334;

void Player_SetRootMatrix_80066E0C(UnkStruct80066E0C *arg0, s32 arg1, s32 arg2, s32 arg3) {
    UnkStruct800EC2A0 *temp;

    D_800EC334 = *arg0;
    temp = (UnkStruct800EC2A0 *) ((u8 *) &D_800EC334 - 0x94);
    temp->unkA8 = arg1;
    temp->unkAC = arg2;
    temp->unkB0 = arg3;
    temp->unkE0 |= 1;
}
