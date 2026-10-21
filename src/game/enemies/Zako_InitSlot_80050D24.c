#include "ctx.h"
#include "zako.h"

extern void Zako_SetAnimSet_80052154(Zako *, s32);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern s32 Collision_Set_80071EA4(s32, void *, void *);
extern void Target_Add_8007CDE8(void *);

// Initialises a freshly spawned zako slot (called by Zako_Spawn_800508D8): home position, model,
// per-type flags, collider, then resets the AI state. The reset statements' order pins the
// scheduler and register allocation; keep it as is.
void Zako_InitSlot_80050D24(Zako *z, s32 type) {
    u8 t;
    s16 k;

    z->velZ = 0;
    z->velY = 0;
    z->velX = 0;
    z->turnLeft = 0;
    z->homeX = z->posX;
    z->homeZ = z->posZ;
    z->homeY = z->posY;
    Zako_SetAnimSet_80052154(z, type);
    Zako_SetTypeModel_80052058(z, type);
    z->dir.pad = 3;
    t = z->type;
    if (t != 0xAD && t != 0x18 && t != 0x30 && t != 0x3B && t != 0x70 && t != 0x8E && t != 0x69 &&
        t != 0x3D && t != 0x23 && t != 0x2E && t != 0x45 && t != 0x50 && t != 0x57 && t != 0xC &&
        t != 0x1A && t != 0x1B && t != 0x4F && t != 0x39 && t != 0x40) {
        z->flags.w |= 0x10;
    } else {
        z->flags.w &= ~0x10;
    }

    t = z->type;
    if (t != 0x30 && t != 0x18 && t != 0x3B && t != 0x12 && t != 0x17 && t != 0x3A && t != 0x32 &&
        t != 0x33 && t != 0x24 && t != 0x70 && t != 0x2C && t != 0x71 && t != 0x3D && t != 0x2E &&
        t != 0x45 && t != 0x29 && t != 0x15 && t != 0 && t != 0x55 && t != 0x57 && t != 0x40 &&
        t != 0x62 && t != 0x35 && t != 0x64 && t != 0x65 && t != 0x51 && t != 0x1B) {
        z->flags.w |= 0x4000;
    } else {
        z->flags.w &= ~0x4000;
    }

    t = z->type;
    if (t != 0x37 && t != 0x44 && t != 0x54 && t != 0x3D && t != 0x20 && t != 7 && t != 0x22 && t != 0x56 && t != 0x19 && (t < 0x59 || t > 0x5E)) {
        z->flags.w |= 0x08000000;
    } else {
        z->flags.w &= ~0x08000000;
    }

    if ((z->flags.w & 0x4010) == 0x4010) {
        t = z->type;
        if (t == 1 || t == 4 || t == 9 || t == 0x3F) {
            k = 5;
        } else {
            k = 4;
        }

        Collision_Set_80071EA4(k, &z->posX, z);

        if ((z->flags.w >> 27) & 1) {
            Target_Add_8007CDE8(z->rootTrans);
        }
    }

    z->flags.w &= ~0x20000;
    z->dir.vx = 0x1000;
    z->flags.w &= ~0x80000;
    z->dir.vy = 0;
    z->attack = 1;
    z->dir.vz = 0x1000;
    z->collFlags = -0x7EFD;
    z->kbMode = 0;
    z->kbIndex = 0;
    z->radius = 0x30;
    z->shadowSize = 0x30;
    z->kbForce = 0;
    z->flags.w &= ~0x40;
    z->height = 0x80;
    z->state = 1;
    z->countdown = 0;
    z->flags.w &= ~0xC00000;
    z->turnSpeed = 0x16;
    z->life = 2;
    z->size = 0xA;
    z->unk8F = 0;
    z->flags.w &= ~0x100000;
    z->flags.w &= ~2;
    z->flags.w &= ~0x80;
    z->flags.w &= ~0x200000;
    z->pathIdx = 0;
    z->rotX = 0;
    z->rotZ = 0;
    z->contact = 0;
    z->hitFlash = 0;
    z->parent = z->slot;
    z->unkBC = 0;
    z->unkC0 = 0;
    z->scaleX = 0;
    z->scaleZ = 0;
    z->loopSE = -1;
    z->flags.w &= ~0x4000000;
    z->orbitStep = 0;
    z->flags.w &= ~0x200;
    z->flags.w &= ~0x3000000;
    z->spawner = 0xFF;
    z->weight = 5;
    z->flags.w |= 0x1000;
    z->status = 0;
    z->flags.w |= 0x8000;
    z->flags.w &= ~0x2000;
    z->monkeySignal = 0;
    z->hitAnim = 0;
    z->hit[0] = 0;
    z->hit[1] = 0;
    z->attach0 = 0;
    z->drops = 0x63;
    z->attach1 = 0;
}
