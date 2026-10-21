#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // animation start frame
    u16 end;                            // animation end frame
} Entry;

extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void Shadow_Draw_8001F624(VECTOR *, s32, s32, s32);
// Draws nothing but a shadow: a hit sphere and the shadow sit 797 units from the zako, at an angle that follows the
// animation frame; plays SE 0x81 every 0x16 frames while Spike is within 0x400 of home.
// Main's ZakoAI_Type59to5E runs this for types 0x59-0x5E at levels 7 and 14; types 0x59-0x5B take the branch below.
void ZakoAI_Type59_Update_8013D770(Zako *obj) {
    VECTOR v;
    Entry *e;
    s32 a;
    s32 s;
    s32 c;
    s32 t;

    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 0x3C;
        obj->turnSpeed = 0x5B;
        obj->radius = 100;
        obj->collFlags = -0x3EFF;
        obj->attack = 0;
        obj->posY = obj->homeY - 0xD7;
        obj->flags.w |= 0x200;
        obj->anim = 0;
        obj->flags.w &= ~0x1000;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;

        if ((u8)(obj->type - 0x59) < 3) {
            obj->flags.w |= 0x80000;
            obj->animFrame = (((Entry *)obj->animTable)[obj->anim].start + ((Entry *)obj->animTable)[obj->anim].end) >> 1;
        } else {
            obj->flags.w &= ~0x80000;
        }

        Obj_Countdown_800558AC(obj, 0);
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    if (obj->countdown != 0) {
        obj->countdown--;
    } else {
        Obj_Countdown_800558AC(obj, 0x16);

        if (Player_WithinXZ_80057114(obj->homeX, obj->homeZ, 0x400) != 0) {
            Obj_PlaySE_80055424(obj, 0x81);
        }
    }

    if ((obj->flags.w >> 19) & 1) {
        t = obj->animFrame - 2;
        if (t < obj->animTable[obj->anim * 2]) {
            s32 d = obj->animTable[obj->anim * 2] - t;
            s32 n = obj->animTable[obj->anim * 2 + 1] + 1;
            t = n - d;
        }

        obj->animFrame = t;
    }

    if (!((obj->flags.w >> 2) & 1)) {
        a = ((obj->animFrame - obj->animTable[obj->anim * 2]) << 12) / (obj->animTable[obj->anim * 2 + 1] - obj->animTable[obj->anim * 2] + 1);
        a = (a + 0x5FA) % 4096;
        s = (rcos(a) * 797) >> 12;
        c = (rsin(a) * 797) >> 12;
        Zako_AddHitSphereNear_80058240(obj, 0x78, obj->posX + s, obj->posY, obj->posZ + c, 1, 0x203);
        v.vx = obj->posX + s;
        v.vy = obj->posY;
        v.vz = obj->posZ + c;
        Shadow_Draw_8001F624(&v, Ground_GetHeight_80043420(v.vx, v.vy, v.vz), 100, *(s32 *)0x1F8003FC);
    }
}
