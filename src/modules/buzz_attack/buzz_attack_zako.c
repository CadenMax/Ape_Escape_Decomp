// buzz_attack_zako.c: the Buzz Attack races' enemy types 0x59 and 0x2F, 0x8013D770-0x8013DDD4,
// ZakoAI_Type59_Update_8013D770 .. ZakoAI_Type2F_Update_8013DAEC in address order (3 functions). One of the
// developers' original files, recovered from the link layout: it starts right after the data of the object before
// it (0x8013D72C-0x8013D770): this linker places each object's rodata, data and bss right behind its code, as
// Sony's LIBMCX objects in bns.00E000 show, so data between two runs of code ends an object; it runs to the end of
// the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 1
// of its function starts could begin an object unseen (16-aligned, no padding before it); it shows nothing either
// way, so it is one file as far as the layout shows. The file name is ours: no string in the module names a source
// file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 with gas.
#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // animation start frame
    u16 end;                            // animation end frame; animation end frame (not read in this file)
} Entry;

extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern u8 D_8013DF28_type2FFlameEffect[];
extern u8 D_8013DDE0_type2FRingEffect[];
extern u8 D_800B1FFC_explosionDisc[];

extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void Shadow_Draw_8001F624(VECTOR *, s32, s32, s32);
extern void Zako_PlaceRandomAroundHome_80056D00(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, s32);

// ---- Zako type 0x59 -------------------------------------------------------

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

// ---- Zako type 0x2F -------------------------------------------------------

void ZakoAI_Type2F_PlaySENear_8013DAA0(Zako *z, s32 se) {
    if (Player_WithinXZ_80057114(z->posX, z->posZ, 0xA00) != 0) {
        Obj_PlaySE_80055424(z, se);
    }
}

void ZakoAI_Type2F_Update_8013DAEC(Zako *z) {
    SVECTOR pos;
    s32 i;

    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->attack = 0x201;
        z->collFlags = -0x7DFE;
        z->height = 1;
        z->radius = 1;
        Zako_PlaceRandomAroundHome_80056D00(z, 100);
        z->velY = -0x78 - (s32)((((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) * 5U) >> 5);
        z->posY += 100;
        z->anim = 0;
        z->animFrame = ((Entry *)z->animTable)[0].start;
        z->flags.w |= 8;
    }

    z->velY += 4;
    Obj_ApplyVelocity_80055510(z);

    if (((z->flags.w >> 2) & 1) == 0) {
        pos.vx = z->posX;
        pos.vy = z->posY;
        pos.vz = z->posZ;
        Zako_AddHitSphereNear_80058240(z, 100, z->posX, z->posY, z->posZ, z->attack, z->collFlags);
        Effect_SpawnFrom_8006974C(0xC8, &pos, D_8013DF28_type2FFlameEffect, 0);
        Effect_SpawnFrom_8006974C(0xC8, &pos, D_8013DF28_type2FFlameEffect, 0);

        if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 7) == 0) {
            Effect_SpawnFrom_8006974C(0xC9, &pos, D_8013DF28_type2FFlameEffect, 0);
        }
    }

    if (z->countdown == 0) {
        if (z->homeY < z->posY) {
            pos.vx = z->posX;
            pos.vy = z->homeY;
            pos.vz = z->posZ;
            Effect_SpawnRings_800702E4(&pos, D_8013DDE0_type2FRingEffect, 1, 0, 0);
            Effect_SpawnRings_800702E4(&pos, D_800B1FFC_explosionDisc, 1, 0, 0);

            for (i = 0; i < 16; i++) {
                Effect_SpawnFrom_8006974C(0xCA, &pos, D_8013DF28_type2FFlameEffect, 0);
            }

            Zako_PlaceRandomAroundHome_80056D00(z, 300);
            z->velZ = 0;
            z->velX = 0;
            z->posY = z->homeY;
            z->velY = -0x78 - (s32)((((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) * 5U) >> 5);
            Obj_Countdown_800558AC(z, 0x1E);
            ZakoAI_Type2F_PlaySENear_8013DAA0(z, 0x94);
            ZakoAI_Type2F_PlaySENear_8013DAA0(z, 0x43);
        }
    } else {
        z->countdown--;
    }
}
