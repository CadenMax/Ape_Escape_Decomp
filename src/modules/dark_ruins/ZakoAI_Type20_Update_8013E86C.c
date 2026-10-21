#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 unk2;
} Entry;

typedef struct State {
    s32 hitState;                       // +0x00 of D_801413F0_type20Stack: 0 none, 1 a segment was hit, 2 a segment was knocked out
    s32 hitCooldown;                    // +0x04 of D_801413F0_type20Stack: frames during which segment hits are ignored
    s32 dropVel;                        // +0x08 of D_801413F0_type20Stack: fall speed of the segments above a knocked-out one (+4 per frame; reversed to -dropVel/4 each time dropOffset reaches 0x118)
    s32 dropOffset;                     // +0x0C of D_801413F0_type20Stack: y offset of the segments above the knocked-out one, up to 0x118 (one segment)
    s32 hitSegment;                     // +0x10 of D_801413F0_type20Stack: segment number (Zako.unk8F) of the segment hit last
    s32 newHit;                         // +0x14 of D_801413F0_type20Stack: 1 when a segment hit has not been handled yet
    s32 spinAngle;                      // +0x18 of D_801413F0_type20Stack: stack spin angle, 0-4095 (alias D_80141408_type20StackSpin)
    s32 unk1C;
    s32 spinAdd;                        // +0x20 of D_801413F0_type20Stack: degrees per frame added to the base spin of 3; +2 after each knockout
} State;

extern State D_801413F0_type20Stack;
extern ZakoGen D_800E7860_zakoGen;
extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;

extern void ZakoAI_Type20_SpawnSegments_8013E74C(Zako *);
extern void ZakoAI_Type20_ClearShots_8013DBF8(void);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void ZakoAI_Type20_HandleHit_8013E680(Zako *);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type20_Spin_8013E810(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type20_StartLoopSE_8013E57C(Zako *);
extern void ZakoAI_Type20_SignalCleared_8013DF08(void);

// ZAKO type 0x20 (D_800AF430_zakoHandlers[0x20]): controller of a spinning stack of type-0x1A segments sharing D_801413F0_type20Stack; knocking out a segment drops the ones above and speeds the stack up; clearing it signals the room's mechanisms.
void ZakoAI_Type20_Update_8013E86C(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 0x32;
        obj->turnSpeed = 0x5B;
        obj->size = 0x10;
        obj->radius = 0xC8;
        obj->height = 0x12C;
        obj->loopSE = -1;
        obj->flags.w &= ~0x1000;
        ZakoAI_Type20_SpawnSegments_8013E74C(obj);
        D_801413F0_type20Stack.hitState = 0;
        D_801413F0_type20Stack.newHit = 0;
        D_801413F0_type20Stack.hitCooldown = 0;
        D_801413F0_type20Stack.unk1C = 0;
        D_801413F0_type20Stack.spinAngle = 0;
        D_801413F0_type20Stack.spinAdd = 0;
        ZakoAI_Type20_ClearShots_8013DBF8();

        if (obj->pathLen != 0) {
            Zako_FacePathPoint_8005868C(obj, 1);
        }

        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    if (D_801413F0_type20Stack.hitCooldown != 0) {
        D_801413F0_type20Stack.hitCooldown--;
    }

    ZakoAI_Type20_HandleHit_8013E680(obj);

    switch (obj->state) {
    case 1:
        if (Zako_IsPlayerOutOfRange_8005656C(obj, obj->posX, obj->posY, obj->posZ, 0x300) == 0) {
            obj->state = 2;
            Obj_Countdown_800558AC(obj, 0x1E);
        }
        break;
    case 2:
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            obj->state = 3;
            ZakoAI_Type20_StartLoopSE_8013E57C(obj);
        }
        break;
    case 3:
        ZakoAI_Type20_Spin_8013E810(obj);
        break;
    case 4:
        ZakoAI_Type20_Spin_8013E810(obj);

        if (D_800EC410_game.frame % 5 == 0) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            if ((D_800AE9D0_rand1 >> 8) & 1) {
                Obj_PlaySE_80055424(obj, 0xB1);
            }
        }

        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            D_801413F0_type20Stack.hitState = 0;
            obj->state = 3;
            ZakoAI_Type20_StartLoopSE_8013E57C(obj);
        }
        break;
    case 5:
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            if (D_800E7860_zakoGen.live != 0) {
                D_801413F0_type20Stack.dropVel += 4;
                D_801413F0_type20Stack.dropOffset += D_801413F0_type20Stack.dropVel;
                if (D_801413F0_type20Stack.dropOffset >= 0x118) {
                    obj->unk8F++;
                    D_801413F0_type20Stack.dropOffset = 0x118;

                    if (D_800E7860_zakoGen.live != 0) {
                        Obj_PlaySE_80055424(obj, 0xB1);
                    }

                    if (obj->unk8F >= 4) {
                        D_801413F0_type20Stack.hitState = 0;
                        obj->state = 3;
                        D_801413F0_type20Stack.hitCooldown = 2;
                        D_801413F0_type20Stack.spinAdd += 2;

                        if (D_800E7860_zakoGen.live != 0) {
                            ZakoAI_Type20_StartLoopSE_8013E57C(obj);
                        }
                    } else {
                        D_801413F0_type20Stack.dropVel = -(D_801413F0_type20Stack.dropVel / 4);
                    }
                }
            } else {
                ZakoAI_Type20_SignalCleared_8013DF08();
                D_801413F0_type20Stack.hitState = 0;
                obj->state = 3;
            }
        }
        break;
    }
}
