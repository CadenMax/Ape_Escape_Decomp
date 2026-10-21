#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Entry;

extern u16 D_800AE9D0_rand1;

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void ZakoAI_Type00_Circle_8013F144(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type00_CheckSwoop_8013F26C(Zako *);
extern void ZakoAI_Type00_Swoop_8013F484(Zako *);
extern void ZakoAI_Type00_FlapSE_8013F100(Zako *);
extern s32 ZakoAI_Type00_IsSpikeInGrab_8013F3A4(Zako *);
extern s32 Zako_MoveToPoint_80055738(Zako *, s32, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void ZakoAI_Type00_UpdateCarry_8013F5FC(Zako *);

// Type 0x00 circles below home (homeY + 0x1F4; y grows down). When Spike is in range it swoops to where he stood; if he is in the grab box (flags bit 0) it rises and flies to (-0xEC2, homeY, 0x731), clearing bit 0 on arrival, and UpdateCarry keeps a grab hit sphere on it while bit 0 is set. In state 7, stick travel (rightTravel/leftTravel >= 0x321) clears bit 0 and returns it to circling.
void ZakoAI_Type00_Update_8013F694(Zako *obj) {
    u16 t;

    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 0x64;
        obj->turnSpeed = 0x16;
        t = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = t;
        obj->orbitAngle = (((t >> 8) * 3 << 12) / 360) % 0x1000;
        obj->collFlags = -0x3F00;
        obj->attack = 0;
        obj->flags.w &= ~0x1000;
        obj->size = 0x1E;
        obj->flags.w |= 0x2000;
        obj->attach0 = Zako_AllocAttachPoint_80057160(obj, 0x11, 0xA1);
        obj->anim = 0;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    switch (obj->state) {
    case 1:
        ZakoAI_Type00_Circle_8013F144(obj);

        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            ZakoAI_Type00_CheckSwoop_8013F26C(obj);
        }
        break;
    case 2:
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 3;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
        }
        break;
    case 3:
        ZakoAI_Type00_Swoop_8013F484(obj);
        break;
    case 4:
        ZakoAI_Type00_FlapSE_8013F100(obj);

        if (ZakoAI_Type00_IsSpikeInGrab_8013F3A4(obj) != 0) {
            obj->orbitAngle = 0;
            obj->flags.w |= 1;
        }

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 5;
            obj->anim = 4;
            obj->animFrame = ((Entry *)obj->animTable)[4].start;
        }
        break;
    case 5:
        obj->posY -= 0x32;
        if (obj->posY - 0x1F4 < obj->homeY - 0x334) {
            if (obj->flags.w & 1) {
                obj->state = 7;
                obj->anim = 1;
                obj->animFrame = ((Entry *)obj->animTable)[1].start;
            } else {
                obj->state = 6;
                obj->anim = 3;
                obj->animFrame = ((Entry *)obj->animTable)[3].start;
            }
        }

        ZakoAI_Type00_FlapSE_8013F100(obj);
        break;
    case 6:
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;
        }
        break;
    case 7:
        ZakoAI_Type00_FlapSE_8013F100(obj);

        if (Zako_MoveToPoint_80055738(obj, -0xEC2, obj->homeY, 0x731, 0x2C) != 0) {
            obj->state = 8;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
            obj->flags.w &= ~1;
            obj->velY = 0x3E;
        } else {
            Obj_ApplyVelocity_80055510(obj);
        }
        break;
    case 8:
        obj->posY += obj->velY;
        obj->velY -= 5;

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;
        }
        break;
    }

    ZakoAI_Type00_UpdateCarry_8013F5FC(obj);
}
