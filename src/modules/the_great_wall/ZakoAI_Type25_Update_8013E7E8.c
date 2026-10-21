#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} AnimEntry;

extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void ZakoAI_Type25_StartOrbit_8013E5C4(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type25_BuzzSE_8013E358(Zako *);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void ZakoAI_Type25_BobToY_8013E51C(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void ZakoAI_Type25_Chase_8013E6F8(Zako *);
extern s32 ZakoAI_Type25_CheckGiveUp_8013E604(Zako *);
extern void ZakoAI_Type25_Fire_8013E3AC(Zako *);

extern Player D_800EC2A0_player;
extern s32 D_800EC2C8_playerPosY;

void ZakoAI_Type25_Update_8013E7E8(Zako *actor) {
    Player *ptr;

    if (((actor->flags.w >> 3) & 1) == 0) {
        actor->attack = 1;
        actor->collFlags = 0x103;
        actor->shadowSize = 0x32;
        actor->radius = 0x96;
        actor->height = 0x82;
        actor->turnSpeed = 0x5B;
        actor->hitAnim = 2;
        actor->drops = 5;
        actor->unkA8 = 0;
        Zako_InitOrbit_80055F3C(actor, 0xC);
        ZakoAI_Type25_StartOrbit_8013E5C4(actor);
        actor->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(actor, actor->radius);
    ZakoAI_Type25_BuzzSE_8013E358(actor);

    switch (actor->state) {
    case 1:
        Zako_OrbitHome_80055E8C(actor, 0xC);
        ZakoAI_Type25_BobToY_8013E51C(actor, actor->homeY);
        Obj_ApplyVelocity_80055510(actor);

        if (Obj_Countdown_800558AC(actor, -1) == 0) {
            if (Player_WithinXZ_80057114(actor->posX, actor->posZ, 0x500) != 0) {
                ptr = &D_800EC2A0_player;
                if (Zako_GetGroundY_80056C78(actor, 0, 0, 0) >= ptr->posY) {
                    if (actor->posY < ptr->posY) {
                        actor->state = 2;
                        actor->scaleZ = 0;
                    }
                }
            }
        }
        break;
    case 2:
        ZakoAI_Type25_Chase_8013E6F8(actor);
        ZakoAI_Type25_BobToY_8013E51C(actor, D_800EC2C8_playerPosY - 0x200);
        Obj_ApplyVelocity_80055510(actor);
        ZakoAI_Type25_CheckGiveUp_8013E604(actor);
        break;
    case 5:
        ZakoAI_Type25_Chase_8013E6F8(actor);
        ZakoAI_Type25_BobToY_8013E51C(actor, D_800EC2C8_playerPosY - 0x200);
        Obj_ApplyVelocity_80055510(actor);

        if (ZakoAI_Type25_CheckGiveUp_8013E604(actor) == 0) {
            if (Obj_Countdown_800558AC(actor, -1) == 0) {
                if (actor->anim == 1) {
                    if (actor->animFrame == ((AnimEntry *)actor->animTable)[actor->anim].start + 0x13) {
                        ZakoAI_Type25_Fire_8013E3AC(actor);
                    }

                    if (actor->animFrame >= ((AnimEntry *)actor->animTable)[actor->anim].end) {
                        ZakoAI_Type25_StartOrbit_8013E5C4(actor);
                    }
                } else {
                    if (actor->animFrame >= ((AnimEntry *)actor->animTable)[actor->anim].end) {
                        actor->anim = 1;
                        actor->animFrame = ((AnimEntry *)actor->animTable)[1].start;
                    }
                }
            }
        }
        break;
    }
}
