// cryptic_relics.c: Cryptic Relics' room code: its enemies and mechanisms, 0x8013D000-0x8013E7F0,
// ZakoAI_Type0D_MoveShot_8013D000 .. CrypticRelics_PathLerp_8013E54C in address order (25 functions). One of the
// developers' original files, recovered from the link layout: it opens the module, at its load address; it runs to
// the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here,
// so only 8 of its function starts could begin an object unseen (16-aligned, no padding before them); none of them
// shows anything either way, so it is one file as far as the layout shows. The file name is ours: no string in the
// module names a source file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 with gas.
#include "ctx.h"
#include "zako.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"
#include "roommodel.h"

typedef struct Unk8013D200Sub {
    char unk0[4];
    u16 unk4;
} Unk8013D200Sub;

typedef struct Anim88 {
    u16 unk0;
    u16 unk2;
} Anim88;

typedef struct Unk8013D670Sub {
    char pad0[0xC];
    u16 unkC;
} Unk8013D670Sub;

typedef struct {
    u16 a, b;
} Key;

typedef struct Foo {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts the event camera
} Foo;

typedef struct Ent {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    u8 pad4[4];
    s16 watchEntry;                     // spawn entry whose state 1 starts the event camera (< 0 = none)
    s16 eventCam;                       // event camera number + 1
} Ent;

typedef struct EntA {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 unk8;                           // 0 hides the room model (areaMask 0) until the chain starts it (PathChainStart / PathChainUpdate show it only when this is 0)
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;                          // start state: copied to state at init; 1 shows the model and puts the box in mode 2 (running); Mechanisms_RestoreStates_8005AF6C writes it from the saved state (1 if the chain was in state 3 when Spike left) (seen in PCSX-Redux, in-game tests round 14)
    s16 unk16;
} EntA;

typedef struct Msg {
    s16 unk0;
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 unk8;
    u16 colFlags;                       // collision flags given to the box when triggered
    s16 target;                         // spawn entry this one triggers
    s16 unkE;
} Msg;

typedef struct Task {
    s16 unk00; // 0x00
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk06; // 0x06
    s16 unk08; // 0x08
    s16 unk0A; // 0x0A
    s16 stopStep;                       // the box stops (mode 1, state 2) once RoomObj.unk32 (path step counter) reaches stopStep*2
    s16 unk0E; // 0x0E
    s16 unk10; // 0x10
    s16 unk12; // 0x12
    s16 unk14; // 0x14
    s16 seStep;                         // SE 0x2A plays when RoomObj.unk32 (path step counter) equals seStep*2
} Task;

typedef struct Anim {
    s16 x;                              // path node x
    s16 y;                              // path node y
    s16 z;                              // path node z
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 duration;                       // segment length in units of 2 frames (lerp over duration*2 frames)
    s16 next;                           // index of the next path node
} Anim;

typedef struct Obj {
    s16 x;                              // 0x00 RoomObj.x
    s16 y;                              // 0x02 RoomObj.y
    s16 z;                              // 0x04 RoomObj.z
    s16 unk6[3];
    s16 phase;                          // 0x0C RoomObj.phase (kind 2: frame within the current segment)
    s16 model;                          // 0x0E RoomObj.model, -1 = none
    s16 unk10[8];
    s16 areaMask;                       // 0x20 RoomObj.areaMask
    s16 unk22;
    s16 baseX;                          // 0x24 RoomObj.baseX (kind 2: the current segment's start)
    s16 baseY;                          // 0x26 RoomObj.baseY
    s16 baseZ;                          // 0x28 RoomObj.baseZ
    s16 unk2A[4];
    s16 unk32;
} Obj;

extern Player D_800EC2A0_player;
extern s32 D_800EC2C8_playerPosY;
extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern u8 D_8013E980_breakableChunks[];

extern void Effect_SpawnPuffStill_8006D5C8(SVECTOR *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void VectorNormalSS(s16 *a, s16 *b);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void Zako_PlayCycleSE_80054240(Zako *);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern s32 Player_WithinXZ_80057114(s32 x, s32 z, s32 r);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern void Zako_SetMoveDir_80055544(Zako *, s16 *, s32, s32);
extern void Zako_WalkOnGround_80056364(Zako *, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s16 Zako_MoveAboveGround_80056400(Zako *, s32);
extern void EventCam_Start_8004D3BC(s32, Ent *);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Mechanism_Trigger_8008FD10(s16, Mechanism *);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Camera_Shake_80048A20(s32 arg0);
extern void RoomModel_BindFromTable_80015CE8(void *arg0, s32 arg1);
extern void Effect_Break_8006AAC0(RoomObj *arg0, s16 arg1, s32 arg2);
extern void Effect_SpawnAtPlayer_8006AB70(void);
extern void Effect_SpawnChunks_80070310(RoomObj *, void *);
extern void Effect_Explosion_8006B450(s32, s32, s32);
extern void Mechanism_FallToGround_80091678(RoomObj *arg0, Mechanism *arg1);
extern void Sound_PlaySE_800878D0(s32 arg0, Task *arg1);
extern s16 RoomObj_AreaMask_80088ACC(Obj *);

s32 Mechanism_PathChainStart_8013DC70(s32 entryIdx, s16 state);
s32 CrypticRelics_PathLerp_8013E54C(Obj *obj);

// ---- Zako type 0x0D -------------------------------------------------------

void ZakoAI_Type0D_MoveShot_8013D000(Zako *z) {
    SVECTOR pos;
    u8 timer;

    timer = z->unk8F;
    if (timer != 0) {
        z->unk8F = timer + 1;
        z->unkBC += z->velX;
        z->unkBE += z->velY;
        z->unkC0 += z->velZ;
        pos.vx = z->unkBC;
        pos.vy = z->unkBE;
        pos.vz = z->unkC0;
        Effect_SpawnPuffStill_8006D5C8(&pos);
        z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0x50, pos.vx, pos.vy, pos.vz, z->attack, z->collFlags);

        if (z->unk8F >= 0x33) {
            z->unk8F = 0;
        }
    }
}

void ZakoAI_Type0D_FireShot_8013D0D0(Zako *z) {
    if (((z->flags.w >> 2) & 1) == 0) {
        if ((z->anim == 2) &&
            (z->animFrame == z->animTable[z->anim * 2] + 7)) {
            z->velX = (z->dir.vx * 15) >> 11;
            z->velY = (z->dir.vy * 15) >> 11;
            z->velZ = (z->dir.vz * 15) >> 11;
            z->unkBC = z->posX + (z->velX * 2);
            z->unkBE = z->posY + (z->velY * 2);
            z->unkC0 = z->posZ + (z->velZ * 2);
            Obj_PlaySE_80055424(z, 0x4D);
            z->unk8F = 1;
            z->flags.w |= 1;
        }
    }
}

s32 ZakoAI_Type0D_PlayerInRange_8013D1CC(Zako *z) {
    return Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, z->searchRadius) == 0;
}

void ZakoAI_Type0D_StartAttack_8013D200(Zako *z) {
    if (ZakoAI_Type0D_PlayerInRange_8013D1CC(z) != 0) {
        z->state = 2;
        z->anim = 1;
        z->animFrame = ((Unk8013D200Sub *)z->animTable)->unk4;
        Obj_PlaySE_80055424(z, 0x62);
        z->unk8F = 0;
    }
}

void ZakoAI_Type0D_AimAtPlayer_8013D254(Zako *z) {
    s16 *dir;

    z->dir.vx = D_800EC2A0_player.posX - z->posX;
    z->dir.vy = D_800EC2A0_player.posY - z->posY;
    z->dir.vz = D_800EC2A0_player.posZ - z->posZ;
    dir = &z->dir.vx;
    VectorNormalSS(dir, dir);
}

void ZakoAI_Type0D_Update_8013D2BC(Zako *z) {
    s32 state;
    s32 anim;
    s32 countdown;
    s16 y;

    if (!z->flags.bits.init) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->radius = 0x3C;
        z->attack = 0x201;
        z->collFlags = -0x7DFE;
        z->height = 0x64;
        z->hitAnim = 3;
        z->drops = 5;
        z->countdown = 0;
        z->anim = 0;
        y = z->homeY - 0xC8;
        z->homeY = y;
        z->posY = y;
        z->flags.bits.rotMode = 2;
        z->animFrame = z->animTable[0];
        z->flags.bits.init = 1;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type0D_AimAtPlayer_8013D254(z);
    state = z->state;
    switch (state) {
    case 1:
        if (z->countdown == 0) {
            ZakoAI_Type0D_StartAttack_8013D200(z);
        }

        if (z->animFrame >= ((Anim88 *)z->animTable)[z->anim].unk2) {
            countdown = z->countdown;
            if (countdown != 0) {
                z->countdown = countdown - 1;
            }
        }
        break;
    case 2:
        ZakoAI_Type0D_FireShot_8013D0D0(z);
        anim = z->anim;
        if (z->animFrame >= ((Anim88 *)z->animTable)[anim].unk2) {
            if (anim == state) {
                z->state = 1;
                z->anim = 0;
                z->animFrame = z->animTable[0];
                z->countdown = 5;
            } else {
                z->anim = state;
                z->animFrame = ((Anim88 *)z->animTable)[2].unk0;
            }
        }
        break;
    }

    ZakoAI_Type0D_MoveShot_8013D000(z);
    Zako_PlayCycleSE_80054240(z);
}

// ---- Zako type 0x0F -------------------------------------------------------

s32 ZakoAI_Type0F_CheckTrigger_8013D49C(Zako *z) {
    s16 groundY;
    s32 ret;

    groundY = Zako_GetGroundY_80056C78(z, 0, 0, 0);
    ret = 0;

    if (D_800EC2C8_playerPosY <= groundY) {
        if (D_800EC2C8_playerPosY > z->posY) {
            ret = Player_WithinXZ_80057114(z->homeX, z->homeZ, 0x600) != 0;
        }
    }

    return ret;
}

void ZakoAI_Type0F_Circle_8013D514(Zako *z) {
    s32 angle;
    s32 offX;
    s32 offZ;

    angle = z->orbitAngle + 0x22;
    z->orbitAngle = angle - ((angle / 0x1000) * 0x1000);

    offX = (rcos(z->orbitAngle) * z->areaRadius) >> 12;
    z->velX = (z->homeX + offX) - z->posX;

    offZ = (rsin(z->orbitAngle) * z->areaRadius) >> 12;
    z->velY = z->homeY - z->posY;
    z->velZ = (z->homeZ + offZ) - z->posZ;

    Zako_SetMoveDir_80055544(z, &z->velX, 0x3C, 0);
    Zako_WalkOnGround_80056364(z, 0x40);
}

void ZakoAI_Type0F_ResetWhenFar_8013D5F0(Zako *z) {
    if ((Player_WithinXZ_80057114(z->homeX, z->homeZ, 0xA00) == 0) && (((z->flags.w >> 2) & 1) != 0)) {
        z->state = 1;
        z->anim = 0;
        z->animFrame = *z->animTable;
        z->posX = z->homeX;
        z->posY = z->homeY + 0x100;
        z->posZ = z->homeZ;
    }
}

void ZakoAI_Type0F_HitCheck_8013D670(Zako *self) {
    if (Zako_PopHitResult_8005830C(self, 0) == 6) {
        self->state = 4;
        self->anim = 3;
        self->animFrame = ((Unk8013D670Sub *)self->animTable)->unkC;
        Obj_PlaySE_80055424(self, 0x51);
        return;
    }

    self->hit[0] = Zako_AddHitSphereNear_80058240(self, 0x96, (s16)self->posX,
                                (s16)(self->posY - ((s16)self->height >> 1)),
                                (s16)self->posZ, self->attack, self->collFlags);
}

void ZakoAI_Type0F_Update_8013D714(Zako *obj) {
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
        if (ZakoAI_Type0F_CheckTrigger_8013D49C(obj)) {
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
        ZakoAI_Type0F_HitCheck_8013D670(obj);
        ZakoAI_Type0F_Circle_8013D514(obj);
        ZakoAI_Type0F_ResetWhenFar_8013D5F0(obj);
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

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_CamOnTriggerInit_8013D950(Foo *e) {
    s32 state;
    Mechanism *trigger;

    e->unk6 = 0;
    trigger = D_800EC410_game.mechanisms + e->watchEntry;
    state = trigger->state;
    if (state == 1) {
        e->state = state;
    } else {
        e->state = 0;
    }

    return 0;
}

s32 Mechanism_CamOnTriggerUpdate_8013D9A4(Ent *e) {
    s16 trigIdx;
    s32 state;
    s32 offset;
    Mechanism *trigger;

    trigIdx = e->watchEntry;
    if (trigIdx < 0) {
        return 0;
    }

    if (e->state != 0) {
        return 0;
    }

    trigger = D_800EC410_game.mechanisms;
    offset = trigIdx * 24;
    trigger = (Mechanism *)((u8 *)trigger + offset);
    state = trigger->state;
    if (state == 1) {
        e->state = state;
        EventCam_Start_8004D3BC(e->eventCam - 1, e);
        D_800EC410_game.freezeFlags = 3;
    }

    return 0;
}

s32 Mechanism_PathChainInit_8013DA34(EntA *e) {
    RoomObj *obj;
    s16 model;

    obj = D_800EC410_game.roomObjs + e->roomObj;
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e->unk6 = 0;
    e->state = e->unk14;

    if (e->unk8 == 0) {
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }
    }

    if (e->unk14 == 1) {
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0xFFFF;
        }

        obj->flags = (obj->flags & 0xFFF0) | 2;
    }

    return 0;
}

s32 Mechanism_PathChainUpdate_8013DAFC(Mechanism *e) {
    RoomObj *obj;
    s32 model;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    switch (e->state) {
    case 0:
        if (e->unkA == 1 && obj->contact >= 0) {
            obj->flags = (obj->flags & 0xFFF0) | 2;

            if (e->unk8 == 0) {
                model = obj->model;
                if (model >= 0) {
                    D_800B4E24_roomModels[model].areaMask = 0xFFFF;
                }
            }

            e->state = 2;

            if (e->unkE >= 0) {
                Mechanism_PathChainStart_8013DC70(e->unkE, 1);
            }
        }
        break;
    case 1:
        if (obj->unk32 >= e->unkC * 2) {
            e->state = 2;

            if (e->unkE >= 0) {
                Mechanism_PathChainStart_8013DC70(e->unkE, 1);
            }
        }
        break;
    case 2:
        if (obj->unk32 >= e->unk10 * 2) {
            obj->flags = (obj->flags & 0xFFF0) | 1;

            if (e->unk12 >= 0) {
                Sound_PlaySEAt_80087AF8(e->unk12, obj);
            }

            e->state = 3;
        }
        break;
    }

    return 0;
}

s32 Mechanism_PathChainStart_8013DC70(s32 entryIdx, s16 state) {
    Mechanism *e;
    RoomObj *obj;
    s16 model;

    e = &D_800EC410_game.mechanisms[entryIdx];
    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 2;

    if (e->unk8 == 0) {
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0xFFFF;
        }
    }

    e->state = state;
    return 0;
}

// Room 0x10 mechanism init (table 0x8013E8C0, update Mechanism_TriggerRelayUpdate_8013DDD8): box mode 1; unk8 == 0 -> state 0, colFlags 0, kind axis bits cleared; else colFlags = unkA, kind axis 0x400 (unkA & 0xE) or 0x500, Mechanism_Trigger(unkC), state 2.
s32 Mechanism_TriggerRelayInit_8013DD08(Mechanism *e) {
    RoomObj *obj;
    u16 kind;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;

    if (e->unk8 == 0) {
        e->state = 0;
        obj->colFlags = 0;
        obj->kind = obj->kind & 0xF0FF;
    } else {
        kind = obj->kind & 0xF0FF;
        obj->colFlags = e->unkA;
        obj->kind = kind;

        if (e->unkA & 0xE) {
            obj->kind = kind | 0x400;
        } else {
            obj->kind = kind | 0x500;
        }

        Mechanism_Trigger_8008FD10(e->unkC, e);
        e->state = 2;
    }

    e->unk6 = 0;
    return 0;
}

// Room 0x10 mechanism update paired with Mechanism_TriggerRelayInit_8013DD08: state 1 (set by Mechanism_Trigger) applies its colFlags field and kind axis 0x400/0x500, triggers entry target and goes to state 2; state 0 keeps colFlags 0.
s32 Mechanism_TriggerRelayUpdate_8013DDD8(Msg *e) {
    RoomObj *obj;
    s16 state;
    u16 kind;
    u16 v;

    obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + e->roomObj * 0x38);
    state = e->state;
    if (state != 1) {
        if (state < 2) {
            if (state == 0) {
                obj->colFlags = 0;
            }
        }
    } else {
        kind = obj->kind & 0xF0FF;
        obj->colFlags = e->colFlags;
        obj->kind = kind;

        if (e->colFlags & 0xE) {
            v = kind | 0x400;
        } else {
            v = kind | 0x500;
        }

        obj->kind = v;
        Mechanism_Trigger_8008FD10(e->target, (Mechanism *)e);
        e->state = 2;
    }

    return 0;
}

s32 Mechanism_SinkBlockInit_8013DE90(Mechanism *e) {
    RoomObj *obj;
    s32 model;
    s32 model2;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;

    if (e->unk8 == 0) {
        e->state = 0;
        e->unk6 = 0;
        obj->colFlags = 1;
        obj->kind = (obj->kind & 0xF0FF) | 0x500;
    } else {
        e->state = 2;
        Mechanism_Trigger_8008FD10(e->unkC, e);
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }

        obj->kind = obj->kind & 0xF0FF;
        model2 = obj->model;
        obj->y = obj->y + e->unk10;

        if (model2 >= 0) {
            D_800B4E24_roomModels[model2].posY = D_800B4E24_roomModels[model2].posY + e->unk10;
        }

        e->unk6 = 0;
    }

    return 0;
}

s32 Mechanism_SinkBlockUpdate_8013DFAC(Mechanism *e) {
    RoomObj *obj;
    s16 depth;
    s32 model;
    s32 model2;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    switch (e->state) {
    case 0:
        if (D_800EC2A0_player.posX >= obj->x - obj->sizeX &&
            obj->x + obj->sizeX >= D_800EC2A0_player.posX &&
            D_800EC2A0_player.posZ >= obj->z - obj->sizeZ &&
            obj->z + obj->sizeZ >= D_800EC2A0_player.posZ &&
            D_800EC2A0_player.posY >= obj->y - obj->sizeY &&
            obj->y >= D_800EC2A0_player.posY) {
            model = obj->model;
            if (model >= 0) {
                D_800B4E24_roomModels[model].areaMask = 0;
            }
        }
        break;
    case 1:
        if (e->unk6 >= e->unkE) {
            Mechanism_Trigger_8008FD10(e->unkC, e);
        }

        depth = (s16)(e->unk6 + 0x20);
        e->unk6 = depth;

        if (e->unk10 < depth) {
            e->state = 2;
            model = obj->model;
            if (model >= 0) {
                D_800B4E24_roomModels[model].areaMask = 0;
            }

            obj->kind = obj->kind & 0xF0FF;
        } else {
            model2 = obj->model;
            obj->y = (s16)(obj->y + 0x20);

            if (model2 >= 0) {
                D_800B4E24_roomModels[model2].posY += 0x20;
            }
        }
        break;
    case 2:
        break;
    }

    return 0;
}

s32 Mechanism_BreakableInit_8013E170(Mechanism *e) {
    RoomObj *obj;
    s16 model;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    if ((e->unk8 >> 8) == 0) {
        e->state = 0;
        e->unk6 = 3;
        e->unkA = 0;
        e->unk16 = 0;
    } else {
        e->state = 2;
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }

        obj->flags |= 0x8000;
    }

    return 0;
}

s32 Mechanism_BreakableUpdate_8013E208(Mechanism *e) {
    RoomObj *obj;
    s16 contact;
    s16 v;
    s32 stage;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    if (e->state == 0) {
        contact = obj->contact;
        if (contact >= 0) {
            Effect_SpawnAtPlayer_8006AB70();
            e->unkA++;
            if (e->unkA >= e->unkC) {
                e->unkA = 0;
                stage = (u8) e->unk6;
                // unk8..count read as an s16[8] list; the array view is what matches (plain pointer indexing swaps an addu)
                if (stage >= 8 || (v = ((struct { s16 a[8]; } *)&e->unk8)->a[stage]) < 0) {
                    e->state = 2;
                    obj->flags |= 0x8000;

                    if (obj->model >= 0) {
                        D_800B4E24_roomModels[obj->model].areaMask = 0;
                        Camera_Shake_80048A20(2);
                        Effect_SpawnChunks_80070310(obj, D_8013E980_breakableChunks);
                        Effect_Explosion_8006B450(obj->x, obj->y, obj->z);
                        Sound_PlaySEAt_80087AF8(0x6C, obj);
                        Pad_Vibrate_8001418C(1, 0xA0, 7);
                    } else {
                        Pad_Vibrate_8001418C(0, 1, 3);
                    }

                    goto end;
                }

                if (obj->model >= 0) {
                    RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[obj->model], v);
                }

                e->unk6++;
            }
        }

        Mechanism_FallToGround_80091678(obj, e);
    }
end:
    return 0;
}

s32 Mechanism_PathMoverInit_8013E3A4(Mechanism *e) {
    RoomObj *obj;
    s16 model;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e->unk6 = 0;
    e->state = e->unk14;

    if (e->unk8 == 0) {
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }
    }

    if (e->unk14 == 1) {
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0xFFFF;
        }

        e->state = 2;

        while (obj->unk32 < e->unkC * 2 + 1) {
            CrypticRelics_PathLerp_8013E54C((Obj *)obj);
        }
    }

    return 0;
}

s32 Mechanism_PathMoverUpdate_8013E4A8(Task *e) {
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + e->roomObj;

    if (e->state == 1) {
        if (obj->unk32 >= (s32)(e->stopStep * 2)) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            e->state = 2;
        }

        if (obj->unk32 == (s32)(e->seStep * 2)) {
            Sound_PlaySE_800878D0(0x2A, e);
        }
    }

    return 0;
}

// ---- Cryptic Relics -------------------------------------------------------

s32 CrypticRelics_PathLerp_8013E54C(Obj *obj) {
    Anim *anim;
    RoomModel *node;
    s16 t;
    s16 model;
    s32 denom;
    s32 nx;
    s32 ny;
    s32 nz;

    if (obj->unk22 < 0) {
        return 0;
    }

    anim = &((Anim *)D_800EC410_game.pathNodes)[obj->unk22];
    t = obj->phase;
    denom = anim->duration * 2;
    nx = (u16)obj->baseX + t * (anim->x - obj->baseX) / denom;
    ny = (u16)obj->baseY + t * (anim->y - obj->baseY) / denom;
    nz = (u16)obj->baseZ + t * (anim->z - obj->baseZ) / denom;
    model = obj->model;

    if (model >= 0) {
        node = D_800B4E24_roomModels;
        node[model].posX = nx;
        node[obj->model].posY = ny;
        node[obj->model].posZ = nz;
    }

    obj->z = nz;
    obj->x = nx;
    obj->y = ny;
    obj->areaMask = RoomObj_AreaMask_80088ACC(obj);
    obj->phase++;
    obj->unk32++;

    if (obj->phase >= anim->duration * 2) {
        obj->phase = 0;
        obj->unk22 = anim->next;
        if (((Anim *)D_800EC410_game.pathNodes)[obj->unk22].duration <= 0) {
            obj->baseX = ((Anim *)D_800EC410_game.pathNodes)[obj->unk22].x;
            obj->baseY = ((Anim *)D_800EC410_game.pathNodes)[obj->unk22].y;
            obj->baseZ = ((Anim *)D_800EC410_game.pathNodes)[obj->unk22].z;
            obj->unk22 = ((Anim *)D_800EC410_game.pathNodes)[obj->unk22].next;
            obj->unk32 = 0;
        } else {
            obj->baseX = anim->x;
            obj->baseY = anim->y;
            obj->baseZ = anim->z;
        }
    }

    return 0;
}
