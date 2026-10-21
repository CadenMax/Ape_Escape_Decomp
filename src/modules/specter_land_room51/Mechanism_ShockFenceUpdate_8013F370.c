#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 unk0;
    s16 unk2;
    s16 roomObj;                        // Mechanism.roomObj
    s16 unk6;
    s16 mode;                           // push direction mode for Mechanism_ShockFenceHit (0-3 fixed, 4 away from the centre, 5/6 by side)
    s16 sizeX;                          // fence half-width (box sizeX, bolts span x +- this)
    s16 sizeY;                          // box sizeY: height above the box base (object y + 0x100); the bolts are drawn inside it
    s16 sizeZ;                          // box half-depth (box sizeZ)
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 loopSE;                         // looping SE 0x66 handle, -1 = none
} Ctrl;

typedef struct {
    s16 x, y, z;
    s16 sizeX, sizeY, sizeZ;            // box sizeZ for Mechanism_ShockFenceHit
} St;

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern u8 D_800E69C8_camRadarView;
extern Player D_800EC2A0_player;

extern void Mechanism_ShockFenceHit_8013F6BC(s32, St *, s32);
extern void Effect_DrawBolt_8006F2D4(SVECTOR *, SVECTOR *, s32);
extern s32 Vec_Length_80046638(s32, s32, s32);
extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, void *);
extern void Sound_StopSE_80088144(s32, s32);

// Draws 6 rows of 2 bolts and calls Mechanism_ShockFenceHit with the box (object y + 0x100). Seen in the running game (ledger: 2026-10-08-ingame-tests-round2 L6, fence-walk / fence-in): stacked rows of jagged lightning across a gap; Spike inside the box is pushed out and hurt. Looped SE 0x66 plays while Spike (or the camera, in transition 0x18 or radar view) is within 0x1000 of (x, y - sizeY/2, z), 0x100 above the box middle.
s32 Mechanism_ShockFenceUpdate_8013F370(Ctrl *p) {
    RoomObj *sp;
    St st;
    SVECTOR v0;
    SVECTOR v1;
    s16 i;

    sp = &D_800EC410_game.roomObjs[p->roomObj];
    sp->flags |= 0x8000;
    st.x = sp->x;
    st.y = sp->y + 0x100;
    st.z = sp->z;
    st.sizeX = p->sizeX;
    st.sizeY = p->sizeY;
    st.sizeZ = p->sizeZ;
    Mechanism_ShockFenceHit_8013F6BC(p->mode, &st, 0x80);

    for (i = 0; i < 6; i++) {
        v0.vx = sp->x - p->sizeX;
        v0.vy = sp->y - ((p->sizeY - 0x100) * i) / 6;
        v0.vz = sp->z;
        v1.vx = sp->x + p->sizeX;
        v1.vy = sp->y - ((p->sizeY - 0x100) * i) / 6;
        v1.vz = sp->z;
        Effect_DrawBolt_8006F2D4(&v0, &v1, (u8)D_800EC410_game.frame * ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8));
        Effect_DrawBolt_8006F2D4(&v0, &v1, (u8)D_800EC410_game.frame * ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8));
    }

    if (D_800EC410_game.transitionReq.b == 0x18 || D_800E69C8_camRadarView == 1) {
        v0 = D_800EC410_game.cameraEye;
    } else {
        v0.vx = D_800EC2A0_player.posX;
        v0.vy = D_800EC2A0_player.posY;
        v0.vz = D_800EC2A0_player.posZ;
    }

    st.y = sp->y - p->sizeY / 2;
    if (Vec_Length_80046638(v0.vx - st.x, v0.vy - st.y, v0.vz - st.z) < 0x1000) {
        if (p->loopSE < 0) {
            p->loopSE = Sound_PlayLooped_800879B8(1, 0x66);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x66, p->loopSE, 0x1000, &st);
        }
    } else if (p->loopSE >= 0) {
        Sound_StopSE_80088144(0x66, p->loopSE);
        p->loopSE = -1;
    }

    return 0;
}
