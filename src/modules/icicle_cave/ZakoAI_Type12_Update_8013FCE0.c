#include "ctx.h"
#include "player.h"
#include "zako.h"
#include "game.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Entry;

extern u16 D_800AE9D0_rand1;
#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern s32 D_801422E0_type12ChaseMinY;

extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 ZakoAI_Type12_ShouldChase_8013F8BC(Zako *);
extern void ZakoAI_Type12_StartChase_8013FA20(Zako *);
extern void ZakoAI_Type12_ReturnHome_8013FC04(Zako *);
extern void ZakoAI_Type12_Spark_8013F7F8(Zako *, s32);
extern void ZakoAI_Type12_Rest_8013F9D4(Zako *);
extern void ZakoAI_Type12_MoveTo_8013FB54(Zako *, s32, s32, s32);
extern s32 ZakoAI_Type12_PlayerInBox_8013F91C(Zako *, s32);
extern void ZakoAI_Type12_AddHitSphere_8013FC4C(Zako *);
extern void ZakoAI_Type12_Tilt_8013FAB8(Zako *);

// Floats near home and flickers between models 0x12 and 0xA7 with zigzag sparks; moves to Spike's posY + 0xD7 (which puts its posY - 0xD7 hit sphere at his posY) and attacks with a hit sphere for 30 frames.
void ZakoAI_Type12_Update_8013FCE0(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        z->turnSpeed = 0x5B;
        D_801422E0_type12ChaseMinY = -0x764;
        z->shadowSize = 0;
        z->anim = 0;
        z->flags.w = (z->flags.w & ~0xC00000) | 0x400000;
        z->animFrame = ((Entry *)z->animTable)[0].start;
        z->animFrame = (((Entry *)z->animTable)[z->anim].end * (RND() >> 8)) / 255;
        Obj_Countdown_800558AC(z, (RND() >> 9) + 0x40);
        z->flags.w |= 8;
    }

    switch (z->state) {
    case 1:
        if (ZakoAI_Type12_ShouldChase_8013F8BC(z) != 0) {
            ZakoAI_Type12_StartChase_8013FA20(z);
        } else {
            ZakoAI_Type12_ReturnHome_8013FC04(z);
        }

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 2;
            Obj_Countdown_800558AC(z, 0xF);
        }
        break;
    case 2:
        if (ZakoAI_Type12_ShouldChase_8013F8BC(z) != 0) {
            ZakoAI_Type12_StartChase_8013FA20(z);
            ZakoAI_Type12_Spark_8013F7F8(z, 1);
        } else {
            ZakoAI_Type12_Spark_8013F7F8(z, D_800EC410_game.frame & 1);
            ZakoAI_Type12_ReturnHome_8013FC04(z);
        }

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type12_Rest_8013F9D4(z);
            ZakoAI_Type12_Spark_8013F7F8(z, 1);
        }
        break;
    case 3:
        if (ZakoAI_Type12_ShouldChase_8013F8BC(z) != 0) {
            ZakoAI_Type12_MoveTo_8013FB54(z, D_800EC2A0_player.posX, D_800EC2A0_player.posY + 0xD7, D_800EC2A0_player.posZ);

            if (ZakoAI_Type12_PlayerInBox_8013F91C(z, 0x96) != 0) {
                z->state = 4;
                z->flags.w &= ~1;
                Obj_Countdown_800558AC(z, 0x1E);
            }
        } else {
            ZakoAI_Type12_Rest_8013F9D4(z);
        }
        break;
    case 4:
        ZakoAI_Type12_Spark_8013F7F8(z, D_800EC410_game.frame & 1);
        ZakoAI_Type12_AddHitSphere_8013FC4C(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 5;
            ZakoAI_Type12_Spark_8013F7F8(z, 1);
            Obj_Countdown_800558AC(z, 0x3C);
        }
        break;
    case 5:
        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type12_Rest_8013F9D4(z);
        }
        break;
    }

    z->turnLeft = 0;
    ZakoAI_Type12_Tilt_8013FAB8(z);
}
