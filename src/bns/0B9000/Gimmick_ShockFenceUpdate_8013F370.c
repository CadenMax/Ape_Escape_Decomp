#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Ctrl;

typedef struct {
    s16 x, y, z;
    s16 a, b, c;
} St;

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern u8 D_800E69C8_camRadarView;
extern Player D_800EC2A0_player;

extern void Gimmick_ShockFenceHit_8013F6BC(s32, St *, s32);
extern void Effect_DrawBolt_8006F2D4(SVECTOR *, SVECTOR *, s32);
extern s32 Vec_Length_80046638(s32, s32, s32);
extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, void *);
extern void Sound_StopSE_80088144(s32, s32);

// // "Shock fence" describes the code: jittered lines plus a hit shape that pushes Spike out of the box. It has not been checked in the emulator.
s32 Gimmick_ShockFenceUpdate_8013F370(Ctrl *p) {
    RoomObj *sp;
    St st;
    SVECTOR v0;
    SVECTOR v1;
    s16 i;

    sp = &D_800EC410_game.roomObjs[p->unk4];
    sp->flags |= 0x8000;
    st.x = sp->x;
    st.y = sp->y + 0x100;
    st.z = sp->z;
    st.a = p->unkA;
    st.b = p->unkC;
    st.c = p->unkE;
    Gimmick_ShockFenceHit_8013F6BC(p->unk8, &st, 0x80);
    for (i = 0; i < 6; i++) {
        v0.vx = sp->x - p->unkA;
        v0.vy = sp->y - ((p->unkC - 0x100) * i) / 6;
        v0.vz = sp->z;
        v1.vx = sp->x + p->unkA;
        v1.vy = sp->y - ((p->unkC - 0x100) * i) / 6;
        v1.vz = sp->z;
        Effect_DrawBolt_8006F2D4(&v0, &v1, (u8)D_800EC410_game.frame * ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8));
        Effect_DrawBolt_8006F2D4(&v0, &v1, (u8)D_800EC410_game.frame * ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8));
    }
    if (D_800EC410_game.exitReason.b == 0x18 || D_800E69C8_camRadarView == 1) {
        v0 = D_800EC410_game.cameraEye;
    } else {
        v0.vx = D_800EC2A0_player.posX;
        v0.vy = D_800EC2A0_player.posY;
        v0.vz = D_800EC2A0_player.posZ;
    }
    st.y = sp->y - p->unkC / 2;
    if (Vec_Length_80046638(v0.vx - st.x, v0.vy - st.y, v0.vz - st.z) < 0x1000) {
        if (p->unk16 < 0) {
            p->unk16 = Sound_PlayLooped_800879B8(1, 0x66);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x66, p->unk16, 0x1000, &st);
        }
    } else if (p->unk16 >= 0) {
        Sound_StopSE_80088144(0x66, p->unk16);
        p->unk16 = -1;
    }
    return 0;
}
