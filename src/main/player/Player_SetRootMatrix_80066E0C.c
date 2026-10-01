#include "ctx.h"

typedef struct UnkStruct80066E0C {
    u8 unk0[0x14];
} UnkStruct80066E0C;

typedef struct UnkStruct800EC2A0 {
    u8 unk0[0xA8];
    s32 rootMatTX;                      // 0xA8 rootMat.t[0]
    s32 rootMatTY;                      // 0xAC rootMat.t[1]
    s32 rootMatTZ;                      // 0xB0 rootMat.t[2]
    u8 unkB4[0x2C];
    s32 flags;                          // 0xE0 Player.flags (|= 1: use rootMat)
} UnkStruct800EC2A0;

extern UnkStruct80066E0C D_800EC334_playerRootMat;

void Player_SetRootMatrix_80066E0C(UnkStruct80066E0C *m, s32 tx, s32 ty, s32 tz) {
    UnkStruct800EC2A0 *temp;

    D_800EC334_playerRootMat = *m;
    temp = (UnkStruct800EC2A0 *) ((u8 *) &D_800EC334_playerRootMat - 0x94);
    temp->rootMatTX = tx;
    temp->rootMatTY = ty;
    temp->rootMatTZ = tz;
    temp->flags |= 1;
}
