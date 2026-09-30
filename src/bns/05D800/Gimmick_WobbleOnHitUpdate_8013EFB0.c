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
extern s32 func_8002FB70(s32);
extern void func_8002FCE0(SVECTOR *, MATRIX *);

// Zako_TriggerGenerator_80052D0C(1) arms the ZAKO generator (D_800E78A2_zakoGenTrigger); the generator-counted types here are 0x3D and 0x45 (both decrement D_800E7860_zakoGen.unk1 on death).
s32 Gimmick_WobbleOnHitUpdate_8013EFB0(SpawnEntry *arg0) {
    MATRIX sp10;
    SVECTOR sp30;
    RoomObj *sp;
    s32 var_s2;

    var_s2 = 0;
    sp = &D_800EC410_game.roomObjs[arg0->roomObj];
    switch (arg0->state) {
    case 0:
        if (sp->contact >= 0) {
            arg0->state = 1;
            arg0->unk6 = arg0->unkA;
            Sound_PlaySEAt_80087AF8(0xAC, sp);
            Camera_Shake_80048A20(0);
            GreatWall_HitEffect_8013D358(sp->x, sp->y, sp->z);
            Zako_TriggerGenerator_80052D0C(1);
        }
        break;
    case 1:
        arg0->unk6 = arg0->unk6 - 1;
        if (arg0->unk6 < 0) {
            arg0->state = 0;
            arg0->unk6 = 0;
        }
        var_s2 = ((-(arg0->unk6 << 9) / arg0->unkA) *
                  func_8002FB70((arg0->unk6 << 13) / arg0->unkA)) / 4096;
        break;
    }
    if (arg0->unkC >= 0) {
        sp30.vy = 0;
        sp30.vz = 0;
        sp30.vx = var_s2;
        func_8002FCE0(&sp30, &sp10);
        *(MATRIX *)D_800B4E24_roomModels[arg0->unkC].mtx = sp10;
    }
    return 0;
}
