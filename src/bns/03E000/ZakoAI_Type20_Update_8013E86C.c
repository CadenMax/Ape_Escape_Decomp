#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct State {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} State;

typedef struct {
    u8 unk0;
    u8 unk1;
} Counter;

extern State D_801413F0_type20Stack;
extern Counter D_800E7860_zakoGen;
extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;

extern void ZakoAI_Type20_SpawnSegments_8013E74C(Zako *);
extern void ZakoAI_Type20_ClearShots_8013DBF8(void);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void func_80058154(Zako *, s32);
extern void ZakoAI_Type20_HandleHit_8013E680(Zako *);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type20_Spin_8013E810(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type20_StartLoopSE_8013E57C(Zako *);
extern void ZakoAI_Type20_SignalCleared_8013DF08(void);

// ZAKO type 0x20 (D_800AF430_zakoHandlers[0x20]): controller of a spinning stack of type-0x1A segments sharing D_801413F0_type20Stack; knocking out a segment drops the ones above and speeds the stack up; clearing it signals the room's gimmicks.
void ZakoAI_Type20_Update_8013E86C(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 0x32;
        obj->turnSpeed = 0x5B;
        obj->size = 0x10;
        obj->radius = 0xC8;
        obj->viewRadius = 0x12C;
        obj->loopSE = -1;
        obj->flags.w &= ~0x1000;
        ZakoAI_Type20_SpawnSegments_8013E74C(obj);
        D_801413F0_type20Stack.unk0 = 0;
        D_801413F0_type20Stack.unk14 = 0;
        D_801413F0_type20Stack.unk4 = 0;
        D_801413F0_type20Stack.unk1C = 0;
        D_801413F0_type20Stack.unk18 = 0;
        D_801413F0_type20Stack.unk20 = 0;
        ZakoAI_Type20_ClearShots_8013DBF8();
        if (obj->pathLen != 0) {
            Zako_FacePathPoint_8005868C(obj, 1);
        }
        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = ((Entry *)obj->animTable)[0].unk0;
        obj->flags.w |= 8;
    }
    func_80058154(obj, obj->radius);
    if (D_801413F0_type20Stack.unk4 != 0) {
        D_801413F0_type20Stack.unk4--;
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
            D_801413F0_type20Stack.unk0 = 0;
            obj->state = 3;
            ZakoAI_Type20_StartLoopSE_8013E57C(obj);
        }
        break;
    case 5:
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            if (D_800E7860_zakoGen.unk1 != 0) {
                D_801413F0_type20Stack.unk8 += 4;
                D_801413F0_type20Stack.unkC += D_801413F0_type20Stack.unk8;
                if (D_801413F0_type20Stack.unkC >= 0x118) {
                    obj->unk8F++;
                    D_801413F0_type20Stack.unkC = 0x118;
                    if (D_800E7860_zakoGen.unk1 != 0) {
                        Obj_PlaySE_80055424(obj, 0xB1);
                    }
                    if (obj->unk8F >= 4) {
                        D_801413F0_type20Stack.unk0 = 0;
                        obj->state = 3;
                        D_801413F0_type20Stack.unk4 = 2;
                        D_801413F0_type20Stack.unk20 += 2;
                        if (D_800E7860_zakoGen.unk1 != 0) {
                            ZakoAI_Type20_StartLoopSE_8013E57C(obj);
                        }
                    } else {
                        D_801413F0_type20Stack.unk8 = -(D_801413F0_type20Stack.unk8 / 4);
                    }
                }
            } else {
                ZakoAI_Type20_SignalCleared_8013DF08();
                D_801413F0_type20Stack.unk0 = 0;
                obj->state = 3;
            }
        }
        break;
    }
}
