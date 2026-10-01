#include "ctx.h"

typedef struct {
    s32 unk0;
    u16 unk4;
} Arg0Struct;

typedef struct {
    u8 pad[0xD8];
    s32 unkD8;
    u16 unkDC;
    s16 unkDE;
    u32 unkE0;
} Struct1;

extern s32 D_800EC378_playerPushDir;
extern void Player_PushEffect_8006CEFC(s32 a0, s32 a1, s32 a2);

void Player_SetPush_80066F4C(Arg0Struct *dir, s32 timer) {
    u8 *v1;
    Struct1 *s1;
    s32 dirXY;
    s32 dirZ;

    v1 = (u8 *) &D_800EC378_playerPushDir;
    v1 = v1 - 0xD8;
    s1 = (Struct1 *) v1;

    dirXY = dir->unk0;
    dirZ = dir->unk4;
    s1->unkDE = timer;
    D_800EC378_playerPushDir = dirXY;
    s1->unkDC = dirZ;
    s1->unkE0 |= 8;
    Player_PushEffect_8006CEFC(dirZ, timer, dirXY);
}
