#include "ctx.h"
#include "player.h"

typedef struct Actor {
    s8 pad0[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Actor;

typedef struct Scratch {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    s8 pad16[0x48 - 0x16];
    s16 unk48;
    s16 unk4A;
    u16 unk4C;
} Scratch;

typedef struct Unk800E6980 {
    s8 pad0[0xA];
    s16 unkA;
} Unk800E6980;

extern Player D_800EC2A0_player;
extern Unk800E6980 D_800E6980_camZoneBox;

extern void Camera_GetAimPoint_8004B914(Actor *, s32, DVECTOR *);
extern void Camera_EaseAt_80047578(Actor *, s32, s32, s32);
extern void func_80030200(void *, void *);
extern void Camera_EaseEye_80047484(Actor *, s32, s32, s32);

void PrimitiveBeach_CameraHook_8013D000(Actor *actor) {
    Scratch *sc = (Scratch *) 0x1F800000;
    DVECTOR sp10;
    u16 temp;

    sc->unk10 = D_800EC2A0_player.posX;
    sc->unk12 = D_800EC2A0_player.posY;
    sc->unk14 = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(actor, 2, &sp10);
    sp10.vy += D_800E6980_camZoneBox.unkA;
    sc->unk8 = sc->unk10;
    sc->unkA = D_800EC2A0_player.posY - 0x100;
    sc->unkC = sc->unk14;
    Camera_EaseAt_80047578(actor, 6, 6, 6);
    temp = sc->unk10;
    sc->unk0 = (sp10.vx * 7 + (s16) temp) / 8;
    sc->unk2 = sp10.vy - D_800E6980_camZoneBox.unkA * 2;
    sc->unk48 = temp - actor->unkA;
    sc->unk4A = 0;
    sc->unk4C = sc->unk14 - actor->unkE;
    func_80030200((void *) 0x1F800048, (void *) 0x1F800048);
    sc->unk4 = sc->unk14 - (s16) sc->unk4C / 3;
    Camera_EaseEye_80047484(actor, 6, 6, 6);
}
