#include "ctx.h"
#include "player.h"
#include "zako.h"
#include "game.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

extern u16 D_800AE9D0_rand1;
#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern s32 D_80144850_type12HeightGate;

extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_LoadModel_80052058(Zako *, s32);
extern s32 ZakoAI_Type12_ShouldChase_80141840(Zako *, s32);
extern void ZakoAI_Type12_StartChase_801419F0(Zako *);
extern void ZakoAI_Type12_ReturnHome_80141C1C(Zako *);
extern void ZakoAI_Type12_Spark_8014173C(Zako *, s32);
extern void ZakoAI_Type12_Rest_80141998(Zako *);
extern void ZakoAI_Type12_MoveTo_80141AF8(Zako *, s32, s32, s32);
extern s32 ZakoAI_Type12_PlayerInBox_801418D8(Zako *, s32);
extern void ZakoAI_Type12_AddHitSphere_80141C74(Zako *);
extern void ZakoAI_Type12_Tilt_80141A98(Zako *);

void ZakoAI_Type12_Update_80141CFC(Zako *arg0) {
    if (((arg0->flags.w >> 3) & 1) == 0) {
        arg0->turnSpeed = 0x5B;
        D_80144850_type12HeightGate = -0x365;
        arg0->shadowSize = 0;
        arg0->scaleX = 0;
        arg0->unkA8 = 0;
        arg0->anim = 0;
        arg0->flags.w = (arg0->flags.w & ~0xC00000) | 0x400000;
        arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
        arg0->animFrame = (((Entry *)arg0->animTable)[arg0->anim].unk2 * (RND() >> 8)) / 255;
        Zako_LoadModel_80052058(arg0, 0xA9);
        Obj_Countdown_800558AC(arg0, (RND() >> 9) + 0x40);
        arg0->flags.w |= 8;
    }
    switch (arg0->state) {
    case 1:
        if (ZakoAI_Type12_ShouldChase_80141840(arg0, 1) != 0) {
            ZakoAI_Type12_StartChase_801419F0(arg0);
        } else {
            ZakoAI_Type12_ReturnHome_80141C1C(arg0);
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 2;
            arg0->anim = 1;
            arg0->animFrame = ((Entry *)arg0->animTable)[1].unk0;
            Obj_Countdown_800558AC(arg0, 0xF);
        }
        break;
    case 2:
        if (ZakoAI_Type12_ShouldChase_80141840(arg0, 1) != 0) {
            ZakoAI_Type12_StartChase_801419F0(arg0);
            ZakoAI_Type12_Spark_8014173C(arg0, 2);
        } else {
            ZakoAI_Type12_Spark_8014173C(arg0, D_800EC410_game.frame & 1);
            ZakoAI_Type12_ReturnHome_80141C1C(arg0);
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            ZakoAI_Type12_Rest_80141998(arg0);
            ZakoAI_Type12_Spark_8014173C(arg0, 2);
        }
        break;
    case 3:
        if (ZakoAI_Type12_ShouldChase_80141840(arg0, 0) == 0) {
            arg0->state = 5;
            Obj_Countdown_800558AC(arg0, 0xA);
        } else {
            ZakoAI_Type12_MoveTo_80141AF8(arg0, D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
            if (ZakoAI_Type12_PlayerInBox_801418D8(arg0, 0x96) != 0) {
                arg0->state = 4;
                arg0->anim = 1;
                arg0->animFrame = ((Entry *)arg0->animTable)[1].unk0;
                arg0->flags.w &= ~1;
                Obj_Countdown_800558AC(arg0, 0x1E);
                arg0->unkA8 = 0;
            }
        }
        break;
    case 4:
        ZakoAI_Type12_Spark_8014173C(arg0, D_800EC410_game.frame & 1);
        ZakoAI_Type12_AddHitSphere_80141C74(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 5;
            arg0->anim = 0;
            arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
            ZakoAI_Type12_Spark_8014173C(arg0, 2);
            Obj_Countdown_800558AC(arg0, 0x3C);
        }
        break;
    case 5:
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            ZakoAI_Type12_Rest_80141998(arg0);
        }
        break;
    }
    ZakoAI_Type12_Tilt_80141A98(arg0);
}
