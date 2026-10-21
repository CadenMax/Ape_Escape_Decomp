#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Entry;

extern s32 D_80141160_type01StopAngle;
extern s32 D_8014115C_type01OrbitRadius;
extern u16 D_800AE9D0_rand1;

extern void ZakoAI_Type01_Init_8013E320(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void ZakoAI_Type01_CheckRiderCaught_8013E2D8(Zako *);
extern void ZakoAI_Type01_StepSounds_8013E1C4(Zako *);
extern void ZakoAI_Type01_StepPuff_8013E010(Zako *);
extern void ZakoAI_Type01_TakeBombHit_8013DDF8(Zako *);
extern void ZakoAI_Type01_Orbit_8013E284(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_OrbitPoint_80056258(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type01_AddBodyHitSphere_8013E214(Zako *);
extern void ZakoAI_Type01_PlaceBodyBox_8013DE98(Zako *);

#define ABS(x) ((x) < 0 ? -(x) : (x))

// Type 0x01 orbits its home and carries a Collision_Set(5) body box. It spawns a type 0x30 rider, and the rider throws type 0x4F bombs. A bomb that Spike knocks back into the box (contact 5) damages it (life 3).
// The game's help text says to hit the bombs back at "that Triceratops" to knock the monkey off his back
// (PAL .bin 0x2C24D5 / 0x2C24F4). This type is that Triceratops: seen in PCSX-Redux in room 0x05, where a poked bomb hit
// makes it rear (in-game tests round 4, 2026-10-09-ingame-tests-round4/S3-verdicts.tsv). The room data agrees: the letter (message 77)
// is room 0x05's MessageObj and room 0x05's .ZED places exactly types 0x01, 0x30 and three 0x4F.
// Type 0x30 is a helmeted monkey riding this Triceratops, but a zako, not the catchable monkey: in room 0x05 the
// Monkey slot does not move with the Triceratops (seen in PCSX-Redux, in-game tests round 14).
void ZakoAI_Type01_Update_8013E40C(Zako *obj) {
    u16 t;

    if (!((obj->flags.w >> 3) & 1)) {
        ZakoAI_Type01_Init_8013E320(obj);
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);
    ZakoAI_Type01_CheckRiderCaught_8013E2D8(obj);
    ZakoAI_Type01_StepSounds_8013E1C4(obj);
    ZakoAI_Type01_StepPuff_8013E010(obj);
    ZakoAI_Type01_TakeBombHit_8013DDF8(obj);

    if (obj->life == 0) {
        obj->status = 1;
    }

    switch (obj->state) {
    case 1:
        ZakoAI_Type01_Orbit_8013E284(obj);

        if (obj->life == 0 && ABS(obj->orbitAngle - D_80141160_type01StopAngle) < 5) {
            obj->state = 5;
        }
        break;
    case 2:
        if (obj->animFrame == ((Entry *)obj->animTable)[obj->anim].start + 0x1E) {
            Obj_PlaySE_80055424(obj, 0xAF);
        }

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 3;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
            Obj_Countdown_800558AC(obj, 0xB4);
        }
        break;
    case 3:
        Zako_OrbitPoint_80056258(obj, obj->homeX, obj->homeZ, D_8014115C_type01OrbitRadius, 7);
        ZakoAI_Type01_AddBodyHitSphere_8013E214(obj);

        if (Obj_Countdown_800558AC(obj, -1) == 0 && obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 4;
            obj->anim = 4;
            obj->animFrame = ((Entry *)obj->animTable)[4].start;
            obj->unkA8 = 0x38;
        }
        break;
    case 4:
        if (obj->unkA8 != 0) {
            obj->unkA8--;
        }

        Zako_OrbitPoint_80056258(obj, obj->homeX, obj->homeZ, D_8014115C_type01OrbitRadius, obj->unkA8 >> 3);

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;
        }
        break;
    case 5:
        switch (obj->anim) {
        case 0:
            ZakoAI_Type01_Orbit_8013E284(obj);
            break;
        case 7:
            if (obj->animFrame == ((Entry *)obj->animTable)[7].start + 0xA) {
                Obj_PlaySE_80055424(obj, 0xAF);
            }
            break;
        }

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            switch (obj->anim) {
            case 0:
                obj->anim = 6;
                obj->animFrame = ((Entry *)obj->animTable)[6].start;
                break;
            case 6:
                obj->anim = 5;
                obj->animFrame = ((Entry *)obj->animTable)[5].start;
                break;
            default:
                t = D_800AE9D0_rand1 * 5 + 1;
                D_800AE9D0_rand1 = t;

                if ((u16)((t >> 8) % 10U) < 4) {
                    obj->anim = 7;
                    obj->animFrame = ((Entry *)obj->animTable)[7].start;
                } else {
                    obj->anim = 5;
                    obj->animFrame = ((Entry *)obj->animTable)[5].start;
                }
                break;
            }
        }
        break;
    }

    ZakoAI_Type01_PlaceBodyBox_8013DE98(obj);
}
