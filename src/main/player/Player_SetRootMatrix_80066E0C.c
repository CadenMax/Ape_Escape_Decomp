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

extern UnkStruct80066E0C D_800EC334_playerRootMat;

void Player_SetRootMatrix_80066E0C(UnkStruct80066E0C *m, s32 tx, s32 ty, s32 tz) {
    UnkStruct800EC2A0 *temp;

    D_800EC334_playerRootMat = *m;
    temp = (UnkStruct800EC2A0 *) ((u8 *) &D_800EC334_playerRootMat - 0x94);
    temp->unkA8 = tx;
    temp->unkAC = ty;
    temp->unkB0 = tz;
    temp->unkE0 |= 1;
}
