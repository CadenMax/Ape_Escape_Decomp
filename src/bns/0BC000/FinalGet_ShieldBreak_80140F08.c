#include "ctx.h"

typedef struct Actor {
    char pad0[0x44];
    s16 unk44;
    char pad46[0x8E - 0x46];
    s16 unk8E;
    s16 unk90;
    s16 unk92;
} Actor;

extern void FinalGet_FloorDebrisSpawn_801407E4(s32, s32);
extern void Effect_Spawn_80069918(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Camera_Shake_80048A20(s32);

void FinalGet_ShieldBreak_80140F08(Actor *arg0, s32 arg1) {
    arg0->unk8E = 0x168;
    arg0->unk92 = 0;
    arg0->unk44 = 0x80;
    FinalGet_FloorDebrisSpawn_801407E4(arg1, 0x20);
    Effect_Spawn_80069918(0x112, arg1);
    Sound_PlaySE_800878D0(0x92);
    Camera_Shake_80048A20(1);
}
