#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Camera_Shake_80048A20(s32);
extern void GreatWall_HitEffect_8013D358(s32, s32, s32);
extern void Zako_TriggerGenerator_80052D0C(s32);
extern s32 rsin(s32);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);

// Zako_TriggerGenerator_80052D0C(1) arms the ZAKO generator (D_800E78A2_zakoGenTrigger); this module's types 0x3D and 0x45 decrement D_800E7860_zakoGen.live when they remove themselves (0x3D at the end of its emerge animation, 0x45 after its path); in room 0x29 (generator mode 3) the hit triggers Zako_Generator3, which spawns type 0x3D in pairs (seen in PCSX-Redux, in-game tests round 14).
s32 Mechanism_WobbleOnHitUpdate_8013EFB0(Mechanism *se) {
    MATRIX mtx;
    SVECTOR rot;
    RoomObj *obj;
    s32 angle;

    angle = 0;
    obj = &D_800EC410_game.roomObjs[se->roomObj];

    switch (se->state) {
    case 0:
        if (obj->contact >= 0) {
            se->state = 1;
            se->unk6 = se->unkA;
            Sound_PlaySEAt_80087AF8(0xAC, obj);
            Camera_Shake_80048A20(0);
            GreatWall_HitEffect_8013D358(obj->x, obj->y, obj->z);
            Zako_TriggerGenerator_80052D0C(1);
        }
        break;
    case 1:
        se->unk6 = se->unk6 - 1;
        if (se->unk6 < 0) {
            se->state = 0;
            se->unk6 = 0;
        }

        angle = ((-(se->unk6 << 9) / se->unkA) *
                  rsin((se->unk6 << 13) / se->unkA)) / 4096;
        break;
    }

    if (se->unkC >= 0) {
        rot.vy = 0;
        rot.vz = 0;
        rot.vx = angle;
        RotMatrixZYX(&rot, &mtx);
        *(MATRIX *)D_800B4E24_roomModels[se->unkC].rotOrMtx = mtx;
    }

    return 0;
}
