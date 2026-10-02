#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Entry;

extern void ZakoAI_Type52_Init_80140214(Zako *);
extern void func_80058154(Zako *, s32);
extern void ZakoAI_Type52_UpdateCollider_8013F844(Zako *);
extern void ZakoAI_Type52_CheckPlayerInArea_8013FDF0(Zako *);
extern void ZakoAI_Type52_Charge_801400B0(Zako *);
extern void ZakoAI_Type52_TurnToPlayer_8013FF1C(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type52_MuzzlePos_8013FA90(Zako *, SVECTOR *);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void ZakoAI_Type52_ZapIfPlayerNear_8013FE94(Zako *);
extern void ZakoAI_Type52_StopZap_8013FE4C(Zako *);
extern void ZakoAI_Type52_SwitchAnimAtEnd_8013FD9C(Zako *, s32);
extern void ZakoAI_Type52_ReturnToStart_80140150(Zako *);

// ZAKO type 0x52 (level 4 / 0x21): charges along its first path segment, turns to Spike and zaps him with jittered bolts (D_801431B0_type52Bolts, 12 x 0x14) from its muzzle; returns to path point 0 when he leaves its area.
// Probably the river's "strange fish" that shocks Spike in the game's help text (PAL .bin 0x2A2B6A / 0x2A2BAD):
// that letter (message 22) is room 0x08's MessageObj, and type 0x52 is the only zapping type in room 0x08's .ZED
// (52 8A 11 32 32 32; 0x8A is a generator entry: zakoHandlers[0x8A] = Zako_Generator1_8005795C). The code does not test for swimming.
void ZakoAI_Type52_Update_801402E8(Zako *obj) {
    SVECTOR v;

    if (!((obj->flags.w >> 3) & 1)) {
        ZakoAI_Type52_Init_80140214(obj);
        obj->flags.w |= 8;
    }
    func_80058154(obj, obj->radius);
    ZakoAI_Type52_UpdateCollider_8013F844(obj);
    switch (obj->state) {
    case 1:
        ZakoAI_Type52_CheckPlayerInArea_8013FDF0(obj);
        break;
    case 2:
        ZakoAI_Type52_Charge_801400B0(obj);
        break;
    case 3:
        ZakoAI_Type52_TurnToPlayer_8013FF1C(obj);
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            ZakoAI_Type52_MuzzlePos_8013FA90(obj, &v);
            if (Player_WithinXZ_80057114(v.vx, v.vz, 0x400) != 0) {
                obj->state = 4;
                obj->anim = 2;
                obj->animFrame = ((Entry *)obj->animTable)[2].start;
                obj->turnSpeed = 5;
                obj->flags.w &= ~1;
            }
        }
        break;
    case 4:
        ZakoAI_Type52_TurnToPlayer_8013FF1C(obj);
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 5;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
        }
        break;
    case 5:
        ZakoAI_Type52_ZapIfPlayerNear_8013FE94(obj);
        ZakoAI_Type52_TurnToPlayer_8013FF1C(obj);
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            if (obj->flags.w & 1) {
                ZakoAI_Type52_StopZap_8013FE4C(obj);
            }
        }
        break;
    case 6:
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 3;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;
            Obj_Countdown_800558AC(obj, 0x3C);
        }
        break;
    case 7:
        ZakoAI_Type52_SwitchAnimAtEnd_8013FD9C(obj, 0);
        ZakoAI_Type52_ReturnToStart_80140150(obj);
        ZakoAI_Type52_CheckPlayerInArea_8013FDF0(obj);
        break;
    }
}
