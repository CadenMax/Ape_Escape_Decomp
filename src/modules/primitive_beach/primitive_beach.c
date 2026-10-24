// primitive_beach.c: Primitive Beach's room code: its enemies and mechanisms, 0x8013D000-0x8013E80C,
// PrimitiveBeach_CameraHook_8013D000 .. Mechanism_TimedSEUpdate_8013E76C in address order (24 functions). One of
// the developers' original files, recovered from the link layout: it opens the module, at its load address; it runs
// to the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned
// here, so only 3 of its function starts could begin an object unseen (16-aligned, no padding before them); none of
// them shows anything either way, so it is one file as far as the layout shows. The file name is ours: no string in
// the module names a source file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 with gas.
#include "ctx.h"
#include "camera.h"
#include "player.h"
#include "zako.h"
#include "game.h"
#include "roomobj.h"
#include "roommodel.h"

typedef struct Actor {
    s8 pad0[0xA];
    s16 eyeX;                           // 0x0A CameraActor.eye.vx
    s16 unkC;
    s16 eyeZ;                           // 0x0E CameraActor.eye.vz
} Actor;

typedef struct Scratch {
    s16 eyeTargetX;                     // eye target x (Camera_EaseEye_80047484)
    s16 eyeTargetY;                     // eye target y
    s16 eyeTargetZ;                     // eye target z
    s16 unk6;
    s16 atTargetX;                      // look-at target x (Camera_EaseAt_80047578)
    s16 atTargetY;                      // look-at target y
    s16 atTargetZ;                      // look-at target z
    s16 unkE;
    u16 focusX;                         // focus x
    u16 focusY;                         // focus y
    u16 focusZ;                         // focus z
    s8 pad16[0x48 - 0x16];
    s16 eyeToFocusX;                    // eye-to-focus vector x (focus - eye, y 0), normalized in place by VectorNormalSS
    s16 eyeToFocusY;                    // see eyeToFocusX (set 0)
    u16 eyeToFocusZ;                    // see eyeToFocusX; eyeTargetZ = focusZ - eyeToFocusZ / 3
} Scratch;

typedef struct AnimEntry {
    u16 start;                          // animation start frame
    u16 end;                            // animation end frame (not read in this file)
} AnimEntry;

typedef struct Entry {
    u16 start;                          // animation start frame
    u16 end;                            // animation end frame
} Entry;

typedef struct Type1DUpdatePlayer {
    char pad0[0x24]; // 0x00
    u16 unk24; // 0x24
    u16 unk26; // 0x26
    u16 unk28; // 0x28
    u16 unk2A; // 0x2A
    u16 unk2C; // 0x2C
} Type1DUpdatePlayer;

typedef struct Sub {
    char pad0[0xC];
    s16 anim3Start;                     // animTable[3].start
} Sub;

typedef struct {
    u16 a, b;
} Key;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec3s;

typedef struct {
    u8 pad0[0x134];
    u8 mode;
    u8 pad135[0x12B];
    s16 x;
} Extra;

typedef struct Arg {
    u8  pad0[0x2];
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 holdTimer;                      // frames held at angle 0 (state 1)
    u8  pad8[0x2];
    u16 angleMax;                       // largest tilt angle
    u8  padC[0xA];
    u16 angle;                          // 0x16 Mechanism.unk16 slot; here the tilt angle (RoomModel_RotateByDir angle)
} Arg;

typedef struct Arg0 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state: 0 falls, 1 holds at 0, 2 rises
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 holdTimer;                      // frames held at angle 0 (state 1)
    s16 dir;                            // TiltPanel_UpdateBox_80092404 dir, 0-7 (it shapes the box differently for 0-3 / 4-7 and switches on all eight); not read in this file, which always rotates with RotateByDir dir 3
    s16 angleMax;                       // largest tilt angle
    s16 model;                          // room model rotated (RoomModel_RotateByDir idx)
    s16 angleUpStep;                    // added to angle per frame while it rises
    s16 unk10; // 0x10
    s16 holdFrames;                     // frames held at angle 0
    s16 angleDownStep;                  // subtracted from angle per frame while it falls
    s16 angle;                          // 0x16 Mechanism.unk16 slot; here the tilt angle (RoomModel_RotateByDir angle)
} Arg0;

extern Player D_800EC2A0_player;
extern CamZoneBox D_800E6980_camZoneBox;
extern u16 D_800AE9D0_rand1;
extern s32 D_800EC2C8_playerPosY;
extern Game D_800EC410_game;
extern u8 D_800E69C8_camRadarView;
extern s16 D_800EC2C4_playerPosX;
extern s16 D_8013E9A4_ambientSePhase;
extern s16 D_8013E9A6_ambientSeTimer;
extern RoomModel *D_800B4E24_roomModels;

extern void Camera_GetAimPoint_8004B914(Actor *, s32, DVECTOR *);
extern void Camera_EaseAt_80047578(Actor *, s32, s32, s32);
extern void VectorNormalSS(void *, void *);
extern void Camera_EaseEye_80047484(Actor *, s32, s32, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnDeflectSparks_8005746C(Zako *, s32, s32, s32);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern s16 Zako_Wander_80055DE0(Zako *, s16, s32);
extern void Zako_WalkSnap_80055480(Zako *);
extern s32 Player_IsWithinBoxXYZ_80056ECC(Zako *arg0, s32 arg1);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern s32 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void Zako_Defeat_80051F3C(Zako *);
extern s32 Zako_IsSpikeInBoxXYZ_80057014(Zako *, s32);
extern void Zako_MoveTowardHome_80055694(Zako *, s16, s32);
extern s32 Player_WithinXZ_80057114(s32 x, s32 z, s32 r);
extern s32 rcos(s16);
extern s32 rsin(s16);
extern void Zako_SetMoveDir_80055544(Zako *, s16 *, s32, s32);
extern void Zako_WalkOnGround_80056364(Zako *, s32);
extern s16 Zako_MoveAboveGround_80056400(Zako *, s32);
extern s32 Sound_AddLoopEntry_8008850C(s32 arg0, s32 arg1, void *arg2);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern void *memset(void *dst, s32 val, s32 len);
extern void Effect_StartLightColumn_8006B37C(Vec3s *arg0);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Sound_PlaySEAt_80087AF8(s32 arg0, RoomObj *arg1);
extern s16 TiltPanel_UpdateBox_80092404(Arg0 *, RoomObj *);
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);

// ---- Primitive Beach ------------------------------------------------------

void PrimitiveBeach_CameraHook_8013D000(Actor *actor) {
    Scratch *sc = (Scratch *) 0x1F800000;
    DVECTOR aim;
    u16 px;

    sc->focusX = D_800EC2A0_player.posX;
    sc->focusY = D_800EC2A0_player.posY;
    sc->focusZ = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(actor, 2, &aim);
    aim.vy += D_800E6980_camZoneBox.half.vy;
    sc->atTargetX = sc->focusX;
    sc->atTargetY = D_800EC2A0_player.posY - 0x100;
    sc->atTargetZ = sc->focusZ;
    Camera_EaseAt_80047578(actor, 6, 6, 6);
    px = sc->focusX;
    sc->eyeTargetX = (aim.vx * 7 + (s16) px) / 8;
    sc->eyeTargetY = aim.vy - D_800E6980_camZoneBox.half.vy * 2;
    sc->eyeToFocusX = px - actor->eyeX;
    sc->eyeToFocusY = 0;
    sc->eyeToFocusZ = sc->focusZ - actor->eyeZ;
    VectorNormalSS((void *) 0x1F800048, (void *) 0x1F800048);
    sc->eyeTargetZ = sc->focusZ - (s16) sc->eyeToFocusZ / 3;
    Camera_EaseEye_80047484(actor, 6, 6, 6);
}

// ---- Zako type 0x1D -------------------------------------------------------

void ZakoAI_Type1D_EnterHitState_8013D168(Zako *e) {
    e->state = 3;
    e->anim = 1;
    e->animFrame = ((AnimEntry *)e->animTable)[1].start;
    e->unkA8 = 0x14;
    e->velZ = 0;
    e->velY = 0;
    e->velX = 0;
    e->animFrame = ((AnimEntry *)e->animTable)[e->anim].start + 0xA;
}

void ZakoAI_Type1D_CheckHits_8013D1BC(Zako *z) {
    if (z->state == 6) {
        return;
    }

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        ZakoAI_Type1D_EnterHitState_8013D168(z);
    }

    switch (z->state) {
    case 1:
    case 2:
        z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0x64, (s16)z->posX, (s16)z->posY, (s16)z->posZ, z->attack, z->collFlags);
        // fall through
    default:
        if ((z->contact >> 28) == 0xB) {
            Obj_PlaySE_80055424(z, 0x67);
            Zako_SpawnDeflectSparks_8005746C(z, 0, 0, 0);
            ZakoAI_Type1D_EnterHitState_8013D168(z);
        }
        break;
    case 3:
    case 4:
    case 5:
        if (((z->contact >> 28) == 0xB) && ((z->flags.b[0] >> 7) == 0)) {
            Zako_TakeHit_80052600(z);
            Zako_PlayHitEffect_80052884(z);
        }
        break;
    }
}

void ZakoAI_Type1D_Wander_8013D2E0(Zako *z) {
    u16 rnd;
    u16 vx;
    s32 vz;
    s32 nx;
    s32 nz;

    if (Zako_Wander_80055DE0(z, z->unkA8, 0x400) != 0) {
        z->state = 2;
    }

    rnd = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = rnd;

    if (((rnd >> 8) & 0x1F) == 0) {
        nx = z->velX;
        nz = z->velZ;
        z->velX = -nx;
        z->velZ = -nz;
    }

    rnd = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = rnd;

    if (((rnd >> 8) & 0x1F) == 0) {
        z->velZ = 0;
        z->velY = 0;
        z->velX = 0;
    }

    rnd = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = rnd;

    if (((rnd >> 8) & 0x1F) == 0) {
        if (z->unkA8 == 0x14) {
            z->unkA8 = 0x23;
            z->velX = (u16)z->velX << 1;
            z->velZ = (u16)z->velZ << 1;
        } else {
            vx = z->velX;
            vz = z->velZ;
            z->unkA8 = 0x14;

            if (((s16)vx * (s16)vx) + (vz * vz) >= 0x1A) {
                z->velX = (s16)vx >> 1;
                z->velZ = (s16)(u16)z->velZ >> 1;
            }
        }
    }

    Zako_WalkSnap_80055480(z);
}

// Type1D state 4 of ZakoAI_Type1D_Update_8013D67C: height = -0x3C while Spike is within the 0x96 box (Player_IsWithinBoxXYZ) else 0x3C; flags bit 7 while within 0x64, which makes ZakoAI_Type1D_CheckHits skip Zako_TakeHit. Same as 046800 ZakoAI_Type1D_NearSpikeImmune_8013E67C.
void ZakoAI_Type1D_NearSpikeImmune_8013D444(Zako *z) {
    s32 radius;

    radius = Player_IsWithinBoxXYZ_80056ECC(z, 0x96);
    if (radius == 0) {
        radius = 0x3C;
    } else {
        radius = -0x3C;
    }

    z->height = radius;

    if (Player_IsWithinBoxXYZ_80056ECC(z, 0x64) != 0) {
        z->flags.w = z->flags.w | 0x80;
    } else {
        z->flags.w = z->flags.w & ~0x80;
    }
}

// turnLeft is used here as a strafe timer (speed scales by turnLeft / 10 below 11) and turnStep only for its sign (side)
void ZakoAI_Type1D_Strafe_8013D4AC(Zako *actor) {
    SVECTOR vel;
    s16 speed;
    s16 timer;

    timer = actor->turnLeft;
    if (timer != 0) {
        if (timer >= 11) {
            speed = actor->unkA8 * 2;
        } else {
            speed = actor->unkA8 * timer / 10 * 2;
        }

        if (actor->turnStep > 0) {
            vel.vx = (actor->dir.vz * speed) >> 12;
            vel.vz = -(actor->dir.vx * speed) >> 12;
        } else {
            vel.vx = -(actor->dir.vz * speed) >> 12;
            vel.vz = (actor->dir.vx * speed) >> 12;
        }

        if (Zako_IsOutsideArea_80055390(actor, 0) == 0) {
            actor->posX += vel.vx;
            actor->posZ += vel.vz;
            actor->posY = (s16)Zako_GetGroundY_80056C78(actor, 0, 0, 0);
        }
    } else {
        actor->state = 1;
    }
}

void ZakoAI_Type1D_InitStats_8013D5FC(Zako *obj) {
    obj->shadowSize = 50;
    obj->turnSpeed = 91;
    obj->radius = 50;
    obj->collFlags = 0x8204;
    obj->attack = 0x600;
    obj->height = 60;
    obj->flags.w &= ~0x10000;
    obj->flags.w &= ~0x1000;
    obj->hitAnim = 2;
    obj->flags.w |= 0x200000;
    obj->drops = 0;
    obj->anim = 0;
    obj->animFrame = *obj->animTable;
    obj->unkA8 = 35;
}

void ZakoAI_Type1D_Update_8013D67C(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type1D_InitStats_8013D5FC(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->kbMode != 0) {
        if (((z->flags.w >> 10) & 1) == 0) {
            z->flags.w = (z->flags.w & ~0xC00000) | 0x400000;
            z->rotX = (z->rotX + 0x1B8) % 0x1000;
        } else {
            z->flags.w &= ~0xC00000;
        }

        return;
    }

    if ((z->flags.w >> 20) & 1) {
        z->flags.w &= ~0x100000;
        Obj_PlaySE_80055424(z, 0x15);
        Zako_Defeat_80051F3C(z);
    }

    ZakoAI_Type1D_CheckHits_8013D1BC(z);

    switch (z->state) {
    case 1:
        ZakoAI_Type1D_Wander_8013D2E0(z);
        break;
    case 2:
        ZakoAI_Type1D_Strafe_8013D4AC(z);
        break;
    case 3:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 4;
            z->anim = 2;
            z->animFrame = ((Entry *)z->animTable)[2].start;
        }
        break;
    case 4:
        ZakoAI_Type1D_NearSpikeImmune_8013D444(z);

        if (Zako_IsSpikeInBoxXYZ_80057014(z, 0x200) == 0) {
            z->state = 5;
            z->anim = 3;
            z->animFrame = ((Entry *)z->animTable)[3].start;
            z->flags.w &= ~0x80;
            z->height = 0x3C;
        }
        break;
    case 5:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 1;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)[0].start;
            Zako_MoveTowardHome_80055694(z, z->unkA8, 0x400);
        }
        break;
    }
}

// ---- Zako type 0x0F -------------------------------------------------------

s32 ZakoAI_Type0F_CheckTrigger_8013D8C0(Zako *z) {
    s16 groundY;
    s32 playerY;
    s32 ret;

    groundY = Zako_GetGroundY_80056C78(z, 0, 0, 0);
    playerY = D_800EC2C8_playerPosY;
    ret = 0;

    if (groundY >= playerY) {
        if (z->posY < playerY) {
            ret = Player_WithinXZ_80057114(z->homeX, z->homeZ, 0x600) != 0;
        }
    }

    return ret;
}

void ZakoAI_Type0F_Circle_8013D938(Zako *z) {
    s16 angle;
    s32 offX;
    s32 offZ;

    angle = (z->orbitAngle + 0x22) % 0x1000;
    z->orbitAngle = angle;
    offX = (rcos(angle) * z->areaRadius) >> 12;
    z->velX = (z->homeX + offX) - z->posX;
    offZ = (rsin(z->orbitAngle) * z->areaRadius) >> 12;
    z->velY = z->homeY - z->posY;
    z->velZ = (z->homeZ + offZ) - z->posZ;
    Zako_SetMoveDir_80055544(z, &z->velX, 0x3C, 0);
    Zako_WalkOnGround_80056364(z, 0x40);
}

void ZakoAI_Type0F_ResetWhenFar_8013DA14(Zako *e) {
    if (Player_WithinXZ_80057114(e->homeX, e->homeZ, 0xA00) == 0) {
        if ((e->flags.w >> 2) & 1) {
            e->state = 1;
            e->anim = 0;
            e->animFrame = *e->animTable;
            e->posX = e->homeX;
            e->posY = e->homeY + 0x100;
            e->posZ = e->homeZ;
        }
    }
}

void ZakoAI_Type0F_HitCheck_8013DA94(Zako *z) {
    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        z->state = 4;
        z->anim = 3;
        z->animFrame = ((struct Sub *)z->animTable)->anim3Start;
        Obj_PlaySE_80055424(z, 0x51);
        return;
    }

    z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0x96, (s16)z->posX, (s16) (z->posY - (z->height >> 1)), (s16)z->posZ, z->attack, z->collFlags);
}

void ZakoAI_Type0F_Update_8013DB38(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->attack = 1;
        obj->shadowSize = 0x32;
        obj->turnSpeed = 0x5B;
        obj->collFlags = -0x7DFD;
        obj->radius = 0x58;
        obj->height = 0x114;
        obj->hitAnim = 4;
        obj->drops = 0;
        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = ((Key *)obj->animTable)[0].a;
        obj->posY = obj->homeY + 0x100;
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    switch (obj->state) {
    case 1:
        if (ZakoAI_Type0F_CheckTrigger_8013D8C0(obj)) {
            obj->state = 2;
            obj->anim = 1;
            obj->animFrame = ((Key *)obj->animTable)[1].a;
            obj->velY = 4;
            obj->hit[0] = ((s32 (*)(Zako *, s32, s16, s16, s16, s16, s16))Zako_AddHitSphereNear_80058240)(obj, 1, obj->posX, obj->posY, obj->posZ, obj->attack, obj->collFlags);
        }
        break;
    case 2:
        if (Zako_MoveAboveGround_80056400(obj, 0) == 0) {
            obj->state = 3;
            obj->anim = 2;
            obj->animFrame = ((Key *)obj->animTable)[2].a;
            Obj_PlaySE_80055424(obj, 0xA2);
        }

        obj->velY += 6;

        if (obj->anim == 1 && obj->animFrame == ((Key *)obj->animTable)[obj->anim].b) {
            obj->anim = 2;
            obj->animFrame = ((Key *)obj->animTable)[2].a;
        }
        break;
    case 3:
        ZakoAI_Type0F_HitCheck_8013DA94(obj);
        ZakoAI_Type0F_Circle_8013D938(obj);
        ZakoAI_Type0F_ResetWhenFar_8013DA14(obj);
        break;
    case 4:
        if (obj->animFrame >= ((Key *)obj->animTable)[obj->anim].b) {
            obj->state = 3;
            obj->anim = 2;
            obj->animFrame = ((Key *)obj->animTable)[2].a;
        }
        break;
    }
}

// ---- Zako type 0x19 -------------------------------------------------------

void ZakoAI_Type19_StartLoopSE_8013DD74(Zako *z) {
    if (z->loopSE == -1) {
        z->loopSE = Sound_AddLoopEntry_8008850C(0x705D, 0x1000, &z->posX);
    }
}

void ZakoAI_Type19_StopLoopSE_8013DDB4(Zako *z) {
    s8 slot;

    slot = z->loopSE;
    if (slot != -1) {
        Sound_FreeLoopSlot_800881F8(slot);
    }

    z->loopSE = -1;
}

void ZakoAI_Type19_StartLightColumn_8013DDF8(Zako *z) {
    Vec3s pos;
    Vec3s tmp;

    memset(&tmp, 0, 8);
    tmp.x = z->posX;
    tmp.y = z->posY;
    tmp.z = z->posZ;
    pos = tmp;
    Effect_StartLightColumn_8006B37C(&pos);
}

void ZakoAI_Type19_Update_8013DE74(Zako *z) {
    s32 state;

    if (!((z->flags.w >> 3) & 1)) {
        z->radius = 0xFA;
        z->height = 0x200;
        z->loopSE = -1;
        z->state = 1;
        z->shadowSize = 0;
        z->anim = 0;
        z->flags.w &= ~0x1000;
        z->animFrame = ((AnimEntry *)z->animTable)->start;
        Zako_DisableCollision_80051E54(z);
        Zako_SetTypeModel_80052058(z, 0x84);
        z->scaleX = 0;
        z->flags.w |= 8;
    }

    if (z->monkeySignal == 1) {
        z->state = 2;
        z->anim = 1;
        z->animFrame = ((AnimEntry *)z->animTable)[1].start;
        Zako_EnableCollision_80051DEC(z);
        Zako_SetTypeModel_80052058(z, 0x84);
        Obj_PlaySE_80055424(z, 0x5C);
    }

    z->monkeySignal = 0;
    Zako_EmptyStub_80058154(z, z->radius);
    state = z->state;
    switch (state) {
    case 1:
        break;
    case 2:
        if (z->animFrame >= ((AnimEntry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = state;
            z->animFrame = ((AnimEntry *)z->animTable)[2].start;
            z->scaleX = 0x12C;
            ZakoAI_Type19_StartLoopSE_8013DD74(z);
            ZakoAI_Type19_StartLightColumn_8013DDF8(z);
        }
        break;
    case 3:
        if (z->scaleX != 0) {
            z->scaleX--;
        } else {
            z->state = 4;
            z->anim = state;
            z->animFrame = ((AnimEntry *)z->animTable)[3].start;
            ZakoAI_Type19_StopLoopSE_8013DDB4(z);
            Obj_PlaySE_80055424(z, 0x5E);
        }
        break;
    case 4:
        if (z->animFrame >= ((AnimEntry *)z->animTable)[z->anim].end) {
            z->state = 1;
            z->anim = 0;
            z->animFrame = ((AnimEntry *)z->animTable)->start;
            Zako_SetTypeModel_80052058(z, 0x19);
            Zako_DisableCollision_80051E54(z);
        }
        break;
    }
}

// ---- Zako type 0x46 -------------------------------------------------------

void ZakoAI_Type46_Update_8013E090(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 50;
        obj->turnSpeed = 91;
        obj->size = 7;
        obj->attack = 1;
        obj->collFlags = 0x103;
        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = *obj->animTable;
        obj->flags.w |= 8;
    }
}

// ---- Primitive Beach ------------------------------------------------------

s32 PrimitiveBeach_AmbientSE_8013E0F4(void) {
    SVECTOR pos;
    u32 base = (u32)&D_800EC410_game;
    Extra *extra;

    extra = (Extra *)(base + 0x8000);
    if (extra->mode == 24 || D_800E69C8_camRadarView == 1) {
        pos.vx = extra->x;
    } else {
        pos.vx = D_800EC2C4_playerPosX;
    }

    pos.vy = -2048;
    pos.vz = -4608;

    if (D_8013E9A4_ambientSePhase == 0) {
        if (D_8013E9A6_ambientSeTimer == 120) {
            ((s32 (*)(s32, SVECTOR *))Sound_PlaySEAt_80087AF8)(172, &pos);
            D_8013E9A4_ambientSePhase = 1;
            D_8013E9A6_ambientSeTimer = 0;
        }
    } else {
        if (D_8013E9A6_ambientSeTimer == 70) {
            ((s32 (*)(s32, SVECTOR *))Sound_PlaySEAt_80087AF8)(173, &pos);
            D_8013E9A4_ambientSePhase = 0;
            D_8013E9A6_ambientSeTimer = 0;
        }
    }

    D_8013E9A6_ambientSeTimer++;
    return 0;
}

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_AutoTiltInit_8013E1E4(Arg *e) {
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + e->roomObj;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    obj->unk32 = obj->sizeX;
    obj->unk34 = obj->sizeY;
    obj->unk36 = obj->sizeZ;
    e->state = 0;
    e->holdTimer = 0;
    e->angle = e->angleMax;
    obj->shape = (s32)TiltPanel_UpdateBox_80092404((Arg0 *)e, obj);
    return 0;
}

s32 Mechanism_AutoTiltUpdate_8013E278(Arg0 *e) {
    RoomObj *obj;
    s32 state;

    obj = D_800EC410_game.roomObjs + e->roomObj;

    switch (e->state) {
    case 0:
        e->angle -= e->angleDownStep;
        if (e->angle < 0) {
            e->angle = 0;
            e->state = 1;
            e->holdTimer = 0;
        }
        break;
    case 1:
        e->holdTimer++;
        if (e->holdFrames < e->holdTimer) {
            e->state = 2;

            if (D_800EC2A0_player.posX >= 0 || D_800EC2A0_player.posZ < -0x7FF) {
                Sound_PlaySEAt_80087AF8(0xB2, obj);
            }
        }
        break;
    case 2:
        e->angle += e->angleUpStep;
        if (e->angleMax < e->angle) {
            e->angle = e->angleMax;
            e->state = 0;
        }
        break;
    }

done:
    obj->shape = TiltPanel_UpdateBox_80092404(e, obj);

    if (e->angleMax / 2 < e->angle) {
        obj->colFlags = 0xE;
    } else {
        obj->colFlags = 6;
    }

    RoomModel_RotateByDir_80091CE4(3, e->model, e->angle);
    return 0;
}

s32 Mechanism_SquashPairInit_8013E424(Mechanism *e) {
    RoomObj *p1;
    RoomObj *p2;
    s16 model;

    p1 = &D_800EC410_game.roomObjs[e->roomObj];
    p1->baseY = p1->sizeY;
    p2 = &D_800EC410_game.roomObjs[e->unkA];
    p2->baseY = p2->sizeY;
    model = p1->model;
    if (model >= 0) {
        *D_800B4E24_roomModels[model].model |= 0x2000;
    }

    if (e->unk14 == 0) {
        e->state = 0;
        e->unk6 = 0;
    } else {
        e->state = 4;
        e->unk6 = 0;
        model = p1->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].frame = 0x2000;
        }

        p1->sizeY = 0;
        p1->flags |= 0x8000;
        p2->sizeY = 0;
        p2->flags |= 0x8000;
    }

    return 0;
}

s32 Mechanism_SquashPairUpdate_8013E52C(Mechanism *e) {
    RoomObj *a = &D_800EC410_game.roomObjs[e->roomObj];
    RoomObj *b = &D_800EC410_game.roomObjs[e->unkA];

    switch (e->state) {
    case 0:
        if (a->contact >= 0 || b->contact >= 0) {
            Camera_Shake_80048A20(0);
            Pad_Vibrate_8001418C(0, 1, 3);
            e->state = 1;
            e->unk6 = 0;
        }
        break;
    case 1:
        e->unk6 += e->unkC;
        if ((s16)e->unk6 > 0x1000) {
            e->unk6 = 0x1000;
            e->state = 2;
        }

        goto common;
    case 2:
        if (a->contact >= 0 || b->contact >= 0) {
            Camera_Shake_80048A20(0);
            Pad_Vibrate_8001418C(0, 1, 3);
            e->state = 3;
        }
        break;
    case 3:
        e->unk6 += e->unkC;
        if ((s16)e->unk6 > 0x2000) {
            e->unk6 = 0x2000;
            e->state = 4;
            a->flags |= 0x8000;
            a = &D_800EC410_game.roomObjs[e->unkA];
            a->flags |= 0x8000;
        }

    common:
        if (a->model >= 0) {
            D_800B4E24_roomModels[a->model].frame = e->unk6;
        }

        a->sizeY = ((0x2000 - (s16)e->unk6) * a->baseY) / 0x2000;
        b->sizeY = ((0x2000 - (s16)e->unk6) * b->baseY) / 0x2000;
        break;
    case 4:
        break;
    }

    return 0;
}

// Room 0x15 mechanism update (init is main's empty Mechanism_EmptyInit_80090F90): plays SE 0x9C at the box when its unk32 counter (a per-kind field, include/roomobj.h) is 2, 0x3C, 0x66 or 0xA0, only while the player is at x < 0 and z >= -0x7FF.
s32 Mechanism_TimedSEUpdate_8013E76C(Mechanism *spawn) {
    RoomObj *obj;
    s16 timer;

    if (D_800EC2A0_player.posX >= 0) {
        return 0;
    }

    if (D_800EC2A0_player.posZ < -0x7FF) {
        return 0;
    }

    obj = &D_800EC410_game.roomObjs[spawn->roomObj];
    timer = obj->unk32;
    if (timer != 2 && timer != 0x3C && timer != 0x66 && timer != 0xA0) {
        return 0;
    }

    Sound_PlaySEAt_80087AF8(0x9C, obj);
    return 0;
}
