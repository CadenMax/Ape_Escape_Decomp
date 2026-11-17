// cryptic_relics.c: Cryptic Relics' room code: its enemies and mechanisms, 0x8013D000-0x8013E7F0,
// ZakoAI_Type0D_MoveShot_8013D000 .. CrypticRelics_PathLerp_8013E54C in address order (25 functions). One of the
// developers' original files, recovered from the link layout: it opens the overlay, at its load address; it runs to
// the end of the overlay's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here,
// so only 8 of its function starts could begin an object unseen (16-aligned, no padding before them); none of them
// shows anything either way, so it is one file as far as the layout shows. The file name is ours: no string in the
// overlay names a source file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 with gas.
// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_EventCam_Start_8004D3BC
#define DECLARES_Sound_PlaySE_800878D0
#define DECLARES_VectorNormalSS
#include "ctx.h"
#include "zako.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"
#include "collision.h"
#include "roommodel.h"
#include "effect.h"
#include "camera.h"
#include "sound.h"
#include "pad.h"
#include "libgte.h"

// Declared as taking 2 arguments (the definition takes 1): the shipped code in this file needs it.
void EventCam_Start_8004D3BC(s32, Mechanism *);

// Declared as taking 2 arguments (the definition takes 1): the shipped code in this file needs it.
s32 Sound_PlaySE_800878D0(s32, Mechanism *);

// Declared as returning void and taking v0 as s16 * and v1 as s16 * (Sony's declaration in libgte.h: s32
// VectorNormalSS(SVECTOR *v0, SVECTOR *v1)): the shipped code in this file needs it.
extern void VectorNormalSS(s16 *a, s16 *b);

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
u8 D_8013E980_breakableChunks[] = { 16, 63, 31, 176, 183, 38, 10, 0, 193, 0, 32, 32 };

s32 Mechanism_PathChainStart_8013DC70(s32 entryIdx, s16 state);
s32 CrypticRelics_PathLerp_8013E54C(RoomObj *obj);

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
        Effect_SpawnPuffStill_8006D5C8((struct PuffBytes *)&pos);
        z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0x50, pos.vx, pos.vy, pos.vz, z->attack, z->collFlags);

        if (z->unk8F >= 0x33) {
            z->unk8F = 0;
        }
    }
}

void ZakoAI_Type0D_FireShot_8013D0D0(Zako *z) {
    if (((z->flags.w >> 2) & 1) == 0) {
        if ((z->anim == 2) &&
            (z->animFrame == z->animTable[z->anim].start + 7)) {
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
        z->state = ZAKO_T0D_STATE_ATTACK;
        z->anim = 1;
        z->animFrame = z->animTable[1].start;
        Obj_PlaySE_80055424(z, SE_ZAKO_START_ATTACK);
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
        z->flags.bits.rotMode = ZAKO_ROT_MODE_DIR;
        z->animFrame = z->animTable[0].start;
        z->flags.bits.init = 1;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type0D_AimAtPlayer_8013D254(z);
    state = z->state;
    switch (state) {
    case ZAKO_T0D_STATE_WAIT:
        if (z->countdown == 0) {
            ZakoAI_Type0D_StartAttack_8013D200(z);
        }

        if (z->animFrame >= z->animTable[z->anim].end) {
            countdown = z->countdown;
            if (countdown != 0) {
                z->countdown = countdown - 1;
            }
        }
        break;
    case ZAKO_T0D_STATE_ATTACK:
        ZakoAI_Type0D_FireShot_8013D0D0(z);
        anim = z->anim;
        if (z->animFrame >= z->animTable[anim].end) {
            if (anim == state) {
                z->state = ZAKO_T0D_STATE_WAIT;
                z->anim = 0;
                z->animFrame = z->animTable[0].start;
                z->countdown = 5;
            } else {
                z->anim = state;
                z->animFrame = z->animTable[2].start;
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
        z->state = ZAKO_T0F_STATE_WAIT;
        z->anim = 0;
        z->animFrame = z->animTable[0].start;
        z->posX = z->homeX;
        z->posY = z->homeY + 0x100;
        z->posZ = z->homeZ;
    }
}

void ZakoAI_Type0F_HitCheck_8013D670(Zako *self) {
    if (Zako_PopHitResult_8005830C(self, 0) == CONTACT_ATTACK_LANDED) {
        self->state = ZAKO_T0F_STATE_ATTACK_LANDED;
        self->anim = 3;
        self->animFrame = self->animTable[3].start;
        Obj_PlaySE_80055424(self, 0x51);
        return;
    }

    self->hit[0] = Zako_AddHitSphereNear_80058240(self, 0x96, self->posX,
                                (self->posY - (self->height >> 1)),
                                self->posZ, self->attack, self->collFlags);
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
        obj->state = ZAKO_T0F_STATE_WAIT;
        obj->anim = 0;
        obj->animFrame = obj->animTable[0].start;
        obj->posY = obj->homeY + 0x100;
        obj->flags.w |= ZAKO_FLAG_INIT;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    switch (obj->state) {
    case ZAKO_T0F_STATE_WAIT:
        if (ZakoAI_Type0F_CheckTrigger_8013D49C(obj)) {
            obj->state = ZAKO_T0F_STATE_DROP;
            obj->anim = 1;
            obj->animFrame = obj->animTable[1].start;
            obj->velY = 4;
            obj->hit[0] = Zako_AddHitSphereNear_80058240(obj, 1, obj->posX, obj->posY, obj->posZ, obj->attack, obj->collFlags);
        }
        break;
    case ZAKO_T0F_STATE_DROP:
        if (Zako_MoveAboveGround_80056400(obj, 0) == 0) {
            obj->state = ZAKO_T0F_STATE_CIRCLE;
            obj->anim = 2;
            obj->animFrame = obj->animTable[2].start;
            Obj_PlaySE_80055424(obj, 0xA2);
        }

        obj->velY += 6;

        if (obj->anim == 1 && obj->animFrame == obj->animTable[obj->anim].end) {
            obj->anim = 2;
            obj->animFrame = obj->animTable[2].start;
        }
        break;
    case ZAKO_T0F_STATE_CIRCLE:
        ZakoAI_Type0F_HitCheck_8013D670(obj);
        ZakoAI_Type0F_Circle_8013D514(obj);
        ZakoAI_Type0F_ResetWhenFar_8013D5F0(obj);
        break;
    case ZAKO_T0F_STATE_ATTACK_LANDED:
        if (obj->animFrame >= obj->animTable[obj->anim].end) {
            obj->state = ZAKO_T0F_STATE_CIRCLE;
            obj->anim = 2;
            obj->animFrame = obj->animTable[2].start;
        }
        break;
    }
}

// ---- Mechanisms -----------------------------------------------------------

// Mechanism fields as Mechanism_Room11CamOnTriggerInit_8013D950 uses them:
//   unk8 (watchEntry): spawn entry whose state 1 starts the event camera
s32 Mechanism_Room11CamOnTriggerInit_8013D950(Mechanism *e) {
    s32 state;
    Mechanism *trigger;

    e->unk6 = 0;
    trigger = D_800EC410_game.mechanisms + e->unk8;
    state = trigger->state;
    if (state == 1) {
        e->state = state;
    } else {
        e->state = ROOM11CAMONTRIGGER_WAIT;
    }

    return 0;
}

// Mechanism fields as Mechanism_Room11CamOnTriggerUpdate_8013D9A4 uses them:
//   unk8 (watchEntry): spawn entry whose state 1 starts the event camera (< 0 = none)
//   unkA (eventCam): event camera number + 1
s32 Mechanism_Room11CamOnTriggerUpdate_8013D9A4(Mechanism *e) {
    s16 trigIdx;
    s32 state;
    s32 offset;
    Mechanism *trigger;

    trigIdx = e->unk8;
    if (trigIdx < 0) {
        return 0;
    }

    if (e->state != ROOM11CAMONTRIGGER_WAIT) {
        return 0;
    }

    trigger = D_800EC410_game.mechanisms;
    offset = trigIdx * 24;
    trigger = (Mechanism *)((u8 *)trigger + offset);
    state = trigger->state;
    if (state == 1) {
        e->state = state;
        EventCam_Start_8004D3BC(e->unkA - 1, e);
        D_800EC410_game.freezeFlags = (FREEZE_PLAYER | FREEZE_MONKEYS);
    }

    return 0;
}

// Mechanism fields as Mechanism_PathChainInit_8013DA34 uses them:
//   unk8: 0 hides the room model (areaMask 0) until the chain starts it (PathChainStart / PathChainUpdate show it only when this is 0)
//   unk14: start state: copied to state at init; 1 shows the model and puts the box in mode 2 (running); Mechanisms_RestoreStates_8005AF6C writes it from the saved state (1 if the chain was in state 3 when Spike left) (seen in game)
s32 Mechanism_PathChainInit_8013DA34(Mechanism *e) {
    RoomObj *obj;
    s16 model;

    obj = D_800EC410_game.roomObjs + e->roomObj;
    obj->flags = (obj->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_LINKS_ONLY;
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

        obj->flags = (obj->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_RUN;
    }

    return 0;
}

s32 Mechanism_PathChainUpdate_8013DAFC(Mechanism *e) {
    RoomObj *obj;
    s32 model;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    switch (e->state) {
    case PATHCHAIN_WAIT:
        if (e->unkA == 1 && obj->contact >= 0) {
            obj->flags = (obj->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_RUN;

            if (e->unk8 == 0) {
                model = obj->model;
                if (model >= 0) {
                    D_800B4E24_roomModels[model].areaMask = 0xFFFF;
                }
            }

            e->state = PATHCHAIN_RUN;

            if (e->unkE >= 0) {
                Mechanism_PathChainStart_8013DC70(e->unkE, 1);
            }
        }
        break;
    case PATHCHAIN_DELAY:
        if (obj->unk32 >= e->unkC * 2) {
            e->state = PATHCHAIN_RUN;

            if (e->unkE >= 0) {
                Mechanism_PathChainStart_8013DC70(e->unkE, 1);
            }
        }
        break;
    case PATHCHAIN_RUN:
        if (obj->unk32 >= e->unk10 * 2) {
            obj->flags = (obj->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_LINKS_ONLY;

            if (e->unk12 >= 0) {
                Sound_PlaySEAt_80087AF8(e->unk12, (Vec3u *)obj);
            }

            e->state = PATHCHAIN_DONE;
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
    obj->flags = (obj->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_RUN;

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
    obj->flags = (obj->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_LINKS_ONLY;

    if (e->unk8 == 0) {
        e->state = TRIGGERRELAY_WAIT;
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
        e->state = TRIGGERRELAY_DONE;
    }

    e->unk6 = 0;
    return 0;
}

// Room 0x10 mechanism update paired with Mechanism_TriggerRelayInit_8013DD08: state 1 (set by Mechanism_Trigger) applies its colFlags field and kind axis 0x400/0x500, triggers entry target and goes to state 2; state 0 keeps colFlags 0.
// Mechanism fields as Mechanism_TriggerRelayUpdate_8013DDD8 uses them:
//   unkA (colFlags): collision flags given to the box when triggered
//   unkC (target): spawn entry this one triggers
s32 Mechanism_TriggerRelayUpdate_8013DDD8(Mechanism *e) {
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
        obj->colFlags = e->unkA;
        obj->kind = kind;

        if (e->unkA & 0xE) {
            v = kind | 0x400;
        } else {
            v = kind | 0x500;
        }

        obj->kind = v;
        Mechanism_Trigger_8008FD10(e->unkC, e);
        e->state = TRIGGERRELAY_DONE;
    }

    return 0;
}

s32 Mechanism_SinkBlockInit_8013DE90(Mechanism *e) {
    RoomObj *obj;
    s32 model;
    s32 model2;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_LINKS_ONLY;

    if (e->unk8 == 0) {
        e->state = SINKBLOCK_WAIT;
        e->unk6 = 0;
        obj->colFlags = COLFLAG_PIT;
        obj->kind = (obj->kind & 0xF0FF) | 0x500;
    } else {
        e->state = SINKBLOCK_SUNK;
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
    case SINKBLOCK_WAIT:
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
    case SINKBLOCK_SINK:
        if (e->unk6 >= e->unkE) {
            Mechanism_Trigger_8008FD10(e->unkC, e);
        }

        depth = e->unk6 + 0x20;
        e->unk6 = depth;

        if (e->unk10 < depth) {
            e->state = SINKBLOCK_SUNK;
            model = obj->model;
            if (model >= 0) {
                D_800B4E24_roomModels[model].areaMask = 0;
            }

            obj->kind = obj->kind & 0xF0FF;
        } else {
            model2 = obj->model;
            obj->y = obj->y + 0x20;

            if (model2 >= 0) {
                D_800B4E24_roomModels[model2].posY += 0x20;
            }
        }
        break;
    case SINKBLOCK_SUNK:
        break;
    }

    return 0;
}

s32 Mechanism_Room12BreakableInit_8013E170(Mechanism *e) {
    RoomObj *obj;
    s16 model;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    if ((e->unk8 >> 8) == 0) {
        e->state = ROOM12BREAKABLE_INTACT;
        e->unk6 = 3;
        e->unkA = 0;
        e->unk16 = 0;
    } else {
        e->state = ROOM12BREAKABLE_BROKEN;
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }

        obj->flags |= ROOMOBJ_FLAG_NO_COLLISION;
    }

    return 0;
}

s32 Mechanism_Room12BreakableUpdate_8013E208(Mechanism *e) {
    RoomObj *obj;
    s16 contact;
    s16 v;
    s32 stage;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    if (e->state == ROOM12BREAKABLE_INTACT) {
        contact = obj->contact;
        if (contact >= 0) {
            Effect_SpawnAtPlayer_8006AB70();
            e->unkA++;
            if (e->unkA >= e->unkC) {
                e->unkA = 0;
                stage = (u8) e->unk6;
                // unk8..count read as an s16[8] list; the array view is what matches (plain pointer indexing swaps an addu)
                if (stage >= 8 || (v = ((struct { s16 a[8]; } *)&e->unk8)->a[stage]) < 0) {
                    e->state = ROOM12BREAKABLE_BROKEN;
                    obj->flags |= ROOMOBJ_FLAG_NO_COLLISION;

                    if (obj->model >= 0) {
                        D_800B4E24_roomModels[obj->model].areaMask = 0;
                        Camera_Shake_80048A20(CAMERA_SHAKE_LARGE);
                        Effect_SpawnChunks_80070310((SVECTOR *)obj, (ChunkParams *)D_8013E980_breakableChunks);
                        Effect_Explosion_8006B450(obj->x, obj->y, obj->z);
                        Sound_PlaySEAt_80087AF8(0x6C, (Vec3u *)obj);
                        Pad_Vibrate_8001418C(PAD_MOTOR_LEVEL, 0xA0, 7);
                    } else {
                        Pad_Vibrate_8001418C(PAD_MOTOR_ON_OFF, 1, 3);
                    }

                    // goto end skips the fall to the shared return; a return 0 here changes the code; needed for the byte match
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
    obj->flags = (obj->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_LINKS_ONLY;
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

        e->state = PATHMOVER_STOPPED;

        while (obj->unk32 < e->unkC * 2 + 1) {
            CrypticRelics_PathLerp_8013E54C(obj);
        }
    }

    return 0;
}

// Mechanism fields as Mechanism_PathMoverUpdate_8013E4A8 uses them:
//   unkC (stopStep): the box stops (mode 1, state 2) once RoomObj.unk32 (path step counter) reaches stopStep*2
//   unk16 (seStep): SE 0x2A plays when RoomObj.unk32 (path step counter) equals seStep*2
s32 Mechanism_PathMoverUpdate_8013E4A8(Mechanism *e) {
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + e->roomObj;

    if (e->state == PATHMOVER_RUN) {
        if (obj->unk32 >= (e->unkC * 2)) {
            obj->flags = (obj->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_LINKS_ONLY;
            e->state = PATHMOVER_STOPPED;
        }

        if (obj->unk32 == (e->unk16 * 2)) {
            Sound_PlaySE_800878D0(0x2A, e);
        }
    }

    return 0;
}

// ---- Cryptic Relics -------------------------------------------------------

s32 CrypticRelics_PathLerp_8013E54C(RoomObj *obj) {
    PathNode *anim;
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

    anim = &(D_800EC410_game.pathNodes)[obj->unk22];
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
        if ((D_800EC410_game.pathNodes)[obj->unk22].duration <= 0) {
            obj->baseX = (D_800EC410_game.pathNodes)[obj->unk22].x;
            obj->baseY = (D_800EC410_game.pathNodes)[obj->unk22].y;
            obj->baseZ = (D_800EC410_game.pathNodes)[obj->unk22].z;
            obj->unk22 = (D_800EC410_game.pathNodes)[obj->unk22].next;
            obj->unk32 = 0;
        } else {
            obj->baseX = anim->x;
            obj->baseY = anim->y;
            obj->baseZ = anim->z;
        }
    }

    return 0;
}

// ---- Mechanism handler tables ----------------------------------------------

// The room mechanism tables in this file's data: D_800AF948_mechanismTables[room] (mechanism_save.c) holds each
// one's address, Mechanisms_StartRoom_8005B558 / Mechanisms_UpdateRoom_8005B6AC run its handlers with each entry of
// the handler's group: the inits up to the first init = 0, the updates up to the first update = 0. A handler whose
// definition takes another view of the entry, or no parameter, or extra ones, is cast to the table's type; it is still
// called with one argument, the entry (0 for a handler with no group).

// Rooms 0xF, 0x65 (D_800AF948_mechanismTables).
MechanismHandler D_8013E860[] = {
    { Mechanism_MoveStepsInit_800917E4, Mechanism_MoveStepsUpdate_8009184C, 0 },
    { RiseOnActor_Init_8008F040, RiseOnActor_Update_8008F19C, 0 },
    { TouchSwitch_Init_80090450, TouchSwitch_Update_800905E0, 0 },
    { FloorSwitch_Init_80090684, FloorSwitch_Update_80090740, 0 },
    { Mechanism_PathMoverInit_8013E3A4, Mechanism_PathMoverUpdate_8013E4A8, 0 },
    { Breakable_Init_80091438, (s32 (*)(Mechanism *))Breakable_Update_800914CC, 0 },
    { MessageObj_Init_80091140, MessageObj_Update_80091258, 0 },
    { 0 },
};

// Room 0x10 (D_800AF948_mechanismTables).
MechanismHandler D_8013E8C0[] = {
    { TouchSwitch_Init_80090450, TouchSwitch_Update_800905E0, 0 },
    { Mechanism_PathChainInit_8013DA34, Mechanism_PathChainUpdate_8013DAFC, 0 },
    { Mechanism_TriggerRelayInit_8013DD08, Mechanism_TriggerRelayUpdate_8013DDD8, 0 },
    { Mechanism_SinkBlockInit_8013DE90, Mechanism_SinkBlockUpdate_8013DFAC, 0 },
    { 0 },
};

// Room 0x11 (D_800AF948_mechanismTables).
MechanismHandler D_8013E8FC[] = {
    { (s32 (*)(Mechanism *))Mechanism_TouchTurnerInit_80090A88, (s32 (*)(Mechanism *))Mechanism_TouchTurnerUpdate_80090ADC, 0 },
    { RiseOnActor_Init_8008F040, RiseOnActor_Update_8008F19C, 0 },
    { TouchSwitch_Init_80090450, TouchSwitch_Update_800905E0, 0 },
    { Breakable_Init_80091438, (s32 (*)(Mechanism *))Breakable_Update_800914CC, 0 },
    { Mechanism_CountRiseInit_8008F548, Mechanism_CountRiseUpdate_8008F61C, 0 },
    { Mechanism_Room11CamOnTriggerInit_8013D950, Mechanism_Room11CamOnTriggerUpdate_8013D9A4, 0 },
    { MessageObj_Init_80091140, MessageObj_Update_80091258, 0 },
    { 0 },
};

// Room 0x12 (D_800AF948_mechanismTables).
MechanismHandler D_8013E95C[] = {
    { Mechanism_Room12BreakableInit_8013E170, Mechanism_Room12BreakableUpdate_8013E208, 0 },
    { MessageObj_Init_80091140, MessageObj_Update_80091258, 0 },
    { 0 },
};
