#include "ctx.h"
#include "player.h"
#include "zako.h"
#include "game.h"

typedef struct Entry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Entry;

extern u16 D_800AE9D0_rand1;
#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern s32 D_80144850_type12HeightGate;

extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern s32 ZakoAI_Type12_ShouldChase_80141840(Zako *, s32);
extern void ZakoAI_Type12_StartChase_801419F0(Zako *);
extern void ZakoAI_Type12_ReturnHome_80141C1C(Zako *);
extern void ZakoAI_Type12_Spark_8014173C(Zako *, s32);
extern void ZakoAI_Type12_Rest_80141998(Zako *);
extern void ZakoAI_Type12_MoveTo_80141AF8(Zako *, s32, s32, s32);
extern s32 ZakoAI_Type12_PlayerInBox_801418D8(Zako *, s32);
extern void ZakoAI_Type12_AddHitSphere_80141C74(Zako *);
extern void ZakoAI_Type12_Tilt_80141A98(Zako *);

void ZakoAI_Type12_Update_80141CFC(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        z->turnSpeed = 0x5B;
        D_80144850_type12HeightGate = -0x365;
        z->shadowSize = 0;
        z->scaleX = 0;
        z->unkA8 = 0;
        z->anim = 0;
        z->flags.w = (z->flags.w & ~0xC00000) | 0x400000;
        z->animFrame = ((Entry *)z->animTable)[0].start;
        z->animFrame = (((Entry *)z->animTable)[z->anim].end * (RND() >> 8)) / 255;
        Zako_SetTypeModel_80052058(z, 0xA9);
        Obj_Countdown_800558AC(z, (RND() >> 9) + 0x40);
        z->flags.w |= 8;
    }

    switch (z->state) {
    case 1:
        if (ZakoAI_Type12_ShouldChase_80141840(z, 1) != 0) {
            ZakoAI_Type12_StartChase_801419F0(z);
        } else {
            ZakoAI_Type12_ReturnHome_80141C1C(z);
        }

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 2;
            z->anim = 1;
            z->animFrame = ((Entry *)z->animTable)[1].start;
            Obj_Countdown_800558AC(z, 0xF);
        }
        break;
    case 2:
        if (ZakoAI_Type12_ShouldChase_80141840(z, 1) != 0) {
            ZakoAI_Type12_StartChase_801419F0(z);
            ZakoAI_Type12_Spark_8014173C(z, 2);
        } else {
            ZakoAI_Type12_Spark_8014173C(z, D_800EC410_game.frame & 1);
            ZakoAI_Type12_ReturnHome_80141C1C(z);
        }

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type12_Rest_80141998(z);
            ZakoAI_Type12_Spark_8014173C(z, 2);
        }
        break;
    case 3:
        if (ZakoAI_Type12_ShouldChase_80141840(z, 0) == 0) {
            z->state = 5;
            Obj_Countdown_800558AC(z, 0xA);
        } else {
            ZakoAI_Type12_MoveTo_80141AF8(z, D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);

            if (ZakoAI_Type12_PlayerInBox_801418D8(z, 0x96) != 0) {
                z->state = 4;
                z->anim = 1;
                z->animFrame = ((Entry *)z->animTable)[1].start;
                z->flags.w &= ~1;
                Obj_Countdown_800558AC(z, 0x1E);
                z->unkA8 = 0;
            }
        }
        break;
    case 4:
        ZakoAI_Type12_Spark_8014173C(z, D_800EC410_game.frame & 1);
        ZakoAI_Type12_AddHitSphere_80141C74(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 5;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)[0].start;
            ZakoAI_Type12_Spark_8014173C(z, 2);
            Obj_Countdown_800558AC(z, 0x3C);
        }
        break;
    case 5:
        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type12_Rest_80141998(z);
        }
        break;
    }

    ZakoAI_Type12_Tilt_80141A98(z);
}
