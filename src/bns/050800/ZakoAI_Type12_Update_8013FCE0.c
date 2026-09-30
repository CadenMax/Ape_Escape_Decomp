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

// // Floats near home and flickers between models 0x12 and 0xA7 with zigzag sparks; chases Spike's head and attacks with a hit sphere for 30 frames.
void ZakoAI_Type12_Update_8013FCE0(Zako *arg0) {
    if (((arg0->flags.w >> 3) & 1) == 0) {
        arg0->turnSpeed = 0x5B;
        D_801422E0_type12ChaseMinY = -0x764;
        arg0->shadowSize = 0;
        arg0->anim = 0;
        arg0->flags.w = (arg0->flags.w & ~0xC00000) | 0x400000;
        arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
        arg0->animFrame = (((Entry *)arg0->animTable)[arg0->anim].unk2 * (RND() >> 8)) / 255;
        Obj_Countdown_800558AC(arg0, (RND() >> 9) + 0x40);
        arg0->flags.w |= 8;
    }
    switch (arg0->state) {
    case 1:
        if (ZakoAI_Type12_ShouldChase_8013F8BC(arg0) != 0) {
            ZakoAI_Type12_StartChase_8013FA20(arg0);
        } else {
            ZakoAI_Type12_ReturnHome_8013FC04(arg0);
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 2;
            Obj_Countdown_800558AC(arg0, 0xF);
        }
        break;
    case 2:
        if (ZakoAI_Type12_ShouldChase_8013F8BC(arg0) != 0) {
            ZakoAI_Type12_StartChase_8013FA20(arg0);
            ZakoAI_Type12_Spark_8013F7F8(arg0, 1);
        } else {
            ZakoAI_Type12_Spark_8013F7F8(arg0, D_800EC410_game.frame & 1);
            ZakoAI_Type12_ReturnHome_8013FC04(arg0);
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            ZakoAI_Type12_Rest_8013F9D4(arg0);
            ZakoAI_Type12_Spark_8013F7F8(arg0, 1);
        }
        break;
    case 3:
        if (ZakoAI_Type12_ShouldChase_8013F8BC(arg0) != 0) {
            ZakoAI_Type12_MoveTo_8013FB54(arg0, D_800EC2A0_player.posX, D_800EC2A0_player.posY + 0xD7, D_800EC2A0_player.posZ);
            if (ZakoAI_Type12_PlayerInBox_8013F91C(arg0, 0x96) != 0) {
                arg0->state = 4;
                arg0->flags.w &= ~1;
                Obj_Countdown_800558AC(arg0, 0x1E);
            }
        } else {
            ZakoAI_Type12_Rest_8013F9D4(arg0);
        }
        break;
    case 4:
        ZakoAI_Type12_Spark_8013F7F8(arg0, D_800EC410_game.frame & 1);
        ZakoAI_Type12_AddHitSphere_8013FC4C(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 5;
            ZakoAI_Type12_Spark_8013F7F8(arg0, 1);
            Obj_Countdown_800558AC(arg0, 0x3C);
        }
        break;
    case 5:
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            ZakoAI_Type12_Rest_8013F9D4(arg0);
        }
        break;
    }
    arg0->turnLeft = 0;
    ZakoAI_Type12_Tilt_8013FAB8(arg0);
}
