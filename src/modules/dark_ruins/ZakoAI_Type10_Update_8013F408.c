#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} AnimEntry;

extern Player D_800EC2A0_player;

extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern s32 ZakoAI_Type10_CheckHit_8013F384(Zako *);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void ZakoAI_Type10_KeepAboveGround_8013F17C(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void ZakoAI_Type10_StartWindup_8013F12C(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type10_Charge_8013F260(Zako *);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void ZakoAI_Type10_StartReturn_8013F0A0(Zako *);
extern void ZakoAI_Type10_Return_8013F19C(Zako *);
extern void Zako_PlayCycleSE_80054240(Zako *);

// ZAKO types 0x10/0x4B (main's ZakoAI_Type10_4B runs this for both at level 5): flier that orbits home, locks Spike's position and charges at a point 200 above his feet.
void ZakoAI_Type10_Update_8013F408(Zako *actor) {
    u8 state;
    u8 count;
    u8 idx;

    if (!((actor->flags.w >> 3) & 1)) {
        actor->shadowSize = 0x32;
        actor->turnSpeed = 0x5B;
        actor->radius = 0x3C;
        actor->attack = 0x201;
        actor->collFlags = -0x7EFD;
        actor->height = 0x64;
        actor->hitAnim = 1;
        actor->drops = 1;
        actor->homeY -= 0xC8;
        actor->posY = (s16) actor->homeY;
        actor->anim = 0;
        actor->flags.w &= ~0x1000;
        actor->animFrame = ((AnimEntry *)actor->animTable)->start;
        Zako_InitOrbit_80055F3C(actor, 8);
        actor->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(actor, actor->radius);

    if (ZakoAI_Type10_CheckHit_8013F384(actor) == 0) {
        state = actor->state;
        switch (state) {
        case 1:
            Zako_OrbitHome_80055E8C(actor, 8);
            Zako_ReturnToHomeY_80055BBC(actor, 8);
            ZakoAI_Type10_KeepAboveGround_8013F17C(actor);

            if (Obj_Countdown_800558AC(actor, -1) == 0) {
                if (Zako_SeesPlayer_800567D8(actor, 0x168, -0x1000, 0x400) != 0) {
                    ZakoAI_Type10_StartWindup_8013F12C(actor);
                }
            }
            break;
        case 2:
            Obj_TurnToward_8005687C(actor, (s16) (D_800EC2A0_player.posX - actor->posX), (s16) (D_800EC2A0_player.posZ - actor->posZ), 0, 0x1000);

            if ((s32) actor->animFrame >= (s32) (((AnimEntry *)actor->animTable)[actor->anim].end - 0xA)) {
                actor->state = 3;
                actor->unkA8 = 0;
                actor->flags.w |= 0x10000;
                actor->unkBC = D_800EC2A0_player.posX;
                actor->unkC0 = D_800EC2A0_player.posZ;
                actor->unkBE = D_800EC2A0_player.posY - 0xC8;
                actor->unk8F = 0;
            }
            break;
        case 3:
            count = actor->unk8F;
            if (count < 3) {
                actor->unk8F = count + 1;

                if ((u8) (count + 1) == state) {
                    Obj_PlaySE_80055424(actor, 0xA6);
                }
            }

            ZakoAI_Type10_Charge_8013F260(actor);

            if (Zako_GetGroundY_80056C78(actor, 0, 0, 0) < actor->posY) {
                ZakoAI_Type10_StartReturn_8013F0A0(actor);
            } else {
                idx = actor->anim;
                if ((u32) actor->animFrame >= (u32) ((AnimEntry *)actor->animTable)[idx].end) {
                    if (idx == 2) {
                        actor->anim = 4;
                        actor->animFrame = ((AnimEntry *)actor->animTable)[4].start;
                    }
                }
            }
            break;
        case 4:
            ZakoAI_Type10_Return_8013F19C(actor);
            break;
        }

        Zako_PlayCycleSE_80054240(actor);
    }
}
