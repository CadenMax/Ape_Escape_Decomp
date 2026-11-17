// time_station_mechanism.c: the Time Station's mechanisms, 0x8013D000-0x8013DB2C,
// Mechanism_CaughtCountModels_8013D000 .. Mechanism_BobbingBodyUpdate_8013D9D4 in address order (9 functions). One
// of the developers' original files, recovered from the link layout: it opens the overlay, at its load address; its
// object's data (0x8013DB2C-0x8013DD50) follows, and this linker puts each object's data right behind its code, so
// the data closes the object (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 1 of its function
// starts could begin an object unseen (16-aligned, no padding before it); it shows nothing either way, so it is one
// file as far as the layout shows. The file name is ours: no string in the overlay names a source file. One setting
// builds the whole file: GCC 2.8.1 -O2 -G0 with gas.
// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_800F5170_captureModel
#include "ctx.h"
#include "roomobj.h"
#include "roommodel.h"
#include "game.h"
#include "monkey.h"
#include "collision.h"
#include "sound.h"
#include "camera.h"
#include "pad.h"
#include "effect.h"
#include "cd.h"
#include "card.h"
#include "player.h"

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

// Overlay-local collision owner at 0x8013DCE0 (in the overlay's data); its shape starts at +0x24 like the
// player's and the monkeys' (include/collision.h).
typedef struct {
    u8 pad0[0x24];
    CollisionShape shape;   // 0x24
    u8 pad5C[4];
    s16 unk60;                          // set to (0x1000, 0, 0) by this init, the same offset as Player.dir (+0x60); nothing in this overlay or the collision code reads it; set to (0x1000, 0, 0) by the init, the same offset as Player.dir (+0x60); not read here
    s16 unk62;
    s16 unk64;
} Unk8013DCE0;

typedef struct {
    u8 pad0[0x24];
    Vec3i pos;
} StructF5170;

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
Unk8013DCE0 D_8013DCE0_bobbingBody = { 0 };

// Declared as `StructF5170 D_800F5170_captureModel` (gadget.h declares `struct CaptureModel D_800F5170_captureModel`):
// the shipped code in this file needs it.
extern StructF5170 D_800F5170_captureModel;

// One room model per monkey caught in this room: binds models unkC.. (table entry unkE) for the first
// `count` of unk8 slots.
s32 Mechanism_CaughtCountModels_8013D000(Mechanism *spawn) {
    s32 count;
    s32 i;

    if (spawn->unkC >= 0 && spawn->unkE >= 0) {
        Monkey_RoomCaughtCheck_80097534(&count);

        for (i = 0; i < spawn->unk8; i++) {
            if (i < count) {
                RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[spawn->unkC + i], spawn->unkE);
            }
        }
    }

    return 0;
}

// Once entry unk8 reaches state 1, switches the object's collision off (flag 0x8000) and hides its model.
s32 Mechanism_HideOnTriggerUpdate_8013D0B4(Mechanism *spawn) {
    RoomObj *obj;
    Mechanism *e;
    s32 idx = spawn->unk8;

    if (idx < 0) {
        return 0;
    }

    obj = &D_800EC410_game.roomObjs[spawn->roomObj];
    e = &D_800EC410_game.mechanisms[idx];

    if (spawn->state == HIDEONTRIGGER_WAIT) {
        s32 state = e->state;
        if (state == 1) {
            spawn->state = state;
            obj->flags |= ROOMOBJ_FLAG_NO_COLLISION;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }
        }
    }

    return 0;
}

// Init: binds the object model to table entry unkE (unk8 == 0) or unk10, and starts it hidden (areaMask 0).
s32 Mechanism_ShowOnTriggerInit_8013D158(Mechanism *spawn) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[spawn->roomObj];
    spawn->state = SHOWONTRIGGER_WAIT;
    spawn->unk6 = 0;

    if (obj->model >= 0) {
        if (spawn->unk8 == 0) {
            RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[obj->model], spawn->unkE);
        } else {
            RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[obj->model], spawn->unk10);
        }

        D_800B4E24_roomModels[obj->model].areaMask = 0;
    }

    return 0;
}

// Once entry unkC reaches state 1: shows the object model, shakes the camera and the pad, then either (unk8 != 0)
// throws effect 0x103 with sound 0x7A every 5 frames for 20 frames, or (unk8 == 0) turns collision off and, over
// 40 frames, hides the model at frame 20 (Player_SetState 0x22 and XA 0xD / 0xF) and throws effect 0x102 with
// sounds 0x4D / 0x5F every 5 frames from there. Ends in state 3. In room 0x5C each entry's room object stands at
// the centre of one of the six boxes that Mechanism_HideOnTriggerUpdate_8013D0B4 hides on the same switch, so the
// model shown takes the box's place (seen in game for an entry with unk8 1: a small brown figure with a
// red-and-white top, white flashes round it). A panel above the door that turned cyan was not tied to them.
s32 Mechanism_ShowOnTriggerUpdate_8013D208(Mechanism *spawn) {
    RoomObj *obj;
    Mechanism *e;
    SVECTOR pos;
    s32 state;

    if (spawn->unkC < 0) {
        return 0;
    }

    obj = &D_800EC410_game.roomObjs[spawn->roomObj];
    e = &D_800EC410_game.mechanisms[spawn->unkC];

    switch (spawn->state) {
    case SHOWONTRIGGER_WAIT:
        state = e->state;
        if (state != 1) {
            break;
        }

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
        }

        Camera_Shake_80048A20(CAMERA_SHAKE_SMALL);
        Pad_Vibrate_8001418C(PAD_MOTOR_ON_OFF, 1, 3);
        pos.vx = obj->x;
        pos.vy = obj->y - 0x80;
        pos.vz = obj->z;

        if (spawn->unk8 == 0) {
            spawn->state = SHOWONTRIGGER_TRAP;
            spawn->unk6 = 0x28;
            obj->flags |= ROOMOBJ_FLAG_NO_COLLISION;
            break;
        }

        spawn->state = state;
        spawn->unk6 = 0x14;
        Sound_PlaySE_800878D0(0x7A);
        Effect_Spawn_80069918(EFFECT_STAR_BURST, &pos);
        break;
    case SHOWONTRIGGER_MONKEY:
        if (--spawn->unk6 < 0) {
            spawn->state = SHOWONTRIGGER_DONE;
            break;
        }

        if (spawn->unk6 % 5 == 0) {
            pos.vx = obj->x - (((RND() >> 7) & 0xFE) - 0x80);
            pos.vy = obj->y - (((RND() >> 7) & 0xFE) + 0x80);
            pos.vz = obj->z - (((RND() >> 7) & 0xFE) - 0x80);
            Sound_PlaySE_800878D0(0x7A);
            Effect_Spawn_80069918(EFFECT_STAR_BURST, &pos);
        }
        break;
    case SHOWONTRIGGER_TRAP:
        if (--spawn->unk6 < 0) {
            spawn->state = SHOWONTRIGGER_DONE;
            break;
        }

        if (spawn->unk6 % 5 == 0 && spawn->unk6 <= 20) {
            if (spawn->unk6 == 20) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
                Player_SetState_80064268(PLAYER_STATE_DEATH);
                Cd_PlayXA_80011F6C((D_800EC410_game.frame & 1) ? 0xD : 0xF);
            }

            pos.vx = obj->x - (((RND() >> 7) & 0xFE) - 0x80);
            pos.vy = obj->y - (((RND() >> 7) & 0xFE) + 0x80);
            pos.vz = obj->z - (((RND() >> 7) & 0xFE) - 0x80);
            Effect_Spawn_80069918(EFFECT_EXPLOSION, &pos);
            Sound_PlaySE_800878D0(0x4D);
            Sound_PlaySE_800878D0(0x5F);
        }
        break;
    }

    return 0;
}

// Clears all eight monkeys, then places monkeys 0-2 (state 4, active) on one of two spawn entries each, picked by
// one random bit apiece: unkC or unk12, unkE or unk14, unk10 or unk16. The chosen entry gets unk8 = monkey + 1
// (Mechanism_RandomMonkeysUpdate_8013D7E8 reads it back).
s32 Mechanism_RandomMonkeysInit_8013D5C0(Mechanism *spawn) {
    s32 i;
    s32 r;
    Mechanism *e;
    RoomObj *obj;
    s32 idx;

    for (i = 7; i >= 0; i--) {
        D_800E55C0_monkeys[i].state = MONKEY_STATE_NOT_YET_NEAR;
    }

    r = ((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 7;

    if (!(r & 1)) {
        e = &D_800EC410_game.mechanisms[spawn->unkC];
    } else {
        e = &D_800EC410_game.mechanisms[spawn->unk12];
    }

    idx = e->roomObj;
    e->unk8 = 1;
    D_800E55C0_monkeys[0].state = MONKEY_STATE_ACTIVE;
    obj = &D_800EC410_game.roomObjs[idx];
    D_800E55C0_monkeys[0].posX = obj->x;
    D_800E55C0_monkeys[0].posY = obj->y;
    D_800E55C0_monkeys[0].posZ = obj->z;

    if (!(r & 2)) {
        e = &D_800EC410_game.mechanisms[spawn->unkE];
    } else {
        e = &D_800EC410_game.mechanisms[spawn->unk14];
    }

    idx = e->roomObj;
    e->unk8 = 2;
    D_800E55C0_monkeys[1].state = MONKEY_STATE_ACTIVE;
    obj = &D_800EC410_game.roomObjs[idx];
    D_800E55C0_monkeys[1].posX = obj->x;
    D_800E55C0_monkeys[1].posY = obj->y;
    D_800E55C0_monkeys[1].posZ = obj->z;

    if (!(r & 4)) {
        e = &D_800EC410_game.mechanisms[spawn->unk10];
    } else {
        e = &D_800EC410_game.mechanisms[spawn->unk16];
    }

    idx = e->roomObj;
    e->unk8 = 3;
    D_800E55C0_monkeys[2].state = MONKEY_STATE_ACTIVE;
    obj = &D_800EC410_game.roomObjs[idx];
    D_800E55C0_monkeys[2].posX = obj->x;
    D_800E55C0_monkeys[2].posY = obj->y;
    D_800E55C0_monkeys[2].posZ = obj->z;
    return 0;
}

// Reads the six entries listed in unkC..unk16: each one that has left state 0 marks monkey unk8 - 1 (when set) as
// state 2 (empty/removed, include/monkey.h); when exactly three have, triggers entry unkA (every frame while the count is 3).
s32 Mechanism_RandomMonkeysUpdate_8013D7E8(Mechanism *spawn) {
    s32 n;
    s32 i;
    s16 *list;
    Mechanism *e;

    n = 0;
    list = &spawn->type;

    for (i = 2; i < 8; i++) {
        e = &D_800EC410_game.mechanisms[list[i + 4]];
        if (e->state != 0) {
            if (e->unk8 != 0) {
                D_800E55C0_monkeys[e->unk8 - 1].state = MONKEY_STATE_GONE;
            }

            n++;
        }
    }

    if (n == 3) {
        Mechanism_Trigger_8008FD10(spawn->unkA, spawn);
    }

    return 0;
}

// Triggers entry unk8 once game.zakoKills (0x8168) reaches unkA.
s32 Mechanism_ZakoKillTriggerUpdate_8013D8A8(Mechanism *spawn) {
    if (D_800EC410_game.zakoKills >= spawn->unkA) {
        Mechanism_Trigger_8008FD10(spawn->unk8, spawn);
    }

    return 0;
}

// Init: puts a type-3 body (radius 0x40, height 0x100) on room model unkC and keeps its y in unkE.
s32 Mechanism_BobbingBodyInit_8013D8F8(Mechanism *spawn) {
    Unk8013DCE0 *d = &D_8013DCE0_bobbingBody;

    d->shape.radius = 0x40;
    d->shape.height = 0x100;
    d->shape.moveX = 0;
    d->shape.moveY = 0;
    d->shape.moveZ = 0;
    d->shape.attack = 0;
    d->shape.flags = 0;
    d->unk60 = 0x1000;
    d->unk62 = 0;
    d->unk64 = 0;
    d->shape.x = D_800B4E24_roomModels[spawn->unkC].posX;
    d->shape.y = D_800B4E24_roomModels[spawn->unkC].posY;
    d->shape.z = D_800B4E24_roomModels[spawn->unkC].posZ;
    Collision_Set_80071EA4(COLLISION_NET_TARGET, &d->shape, (CollisionOwner *)d);
    spawn->state = BOBBINGBODY_BOBBING;
    spawn->unk6 = 0;
    spawn->unkA = 0;
    spawn->unkE = d->shape.y;
    return 0;
}

// Update: the body on room model unkC moves 4 per frame between unkE - 0x100 and unkE + 0x100 (its start height) and the model
// follows; when a type-8 attack shape touches it (contact >> 28 == 8), triggers entry unk8, removes the body and hides the model.
// Every frame it also copies the body position into D_800F5170_captureModel.
s32 Mechanism_BobbingBodyUpdate_8013D9D4(Mechanism *spawn) {
    StructF5170 *c = &D_800F5170_captureModel;
    Unk8013DCE0 *d = &D_8013DCE0_bobbingBody;

    c->pos.x = d->shape.x;
    c->pos.y = d->shape.y;
    c->pos.z = d->shape.z;

    if (spawn->state == BOBBINGBODY_BOBBING) {
        if ((d->shape.contact >> 28) == CONTACT_NET) {
            Mechanism_Trigger_8008FD10(spawn->unk8, spawn);
            Collision_Remove_80072078(&d->shape);
            D_800B4E24_roomModels[spawn->unkC].areaMask = 0;
            spawn->state = BOBBINGBODY_CAUGHT;
        } else {
            if (spawn->unkA == 0) {
                spawn->unk6 += 4;
                if (spawn->unk6 > 0x100) {
                    spawn->unk6 = 0x100;
                    spawn->unkA = 1;
                }
            } else {
                spawn->unk6 -= 4;
                if (spawn->unk6 < -0x100) {
                    spawn->unk6 = -0x100;
                    spawn->unkA = 0;
                }
            }

            D_8013DCE0_bobbingBody.shape.y = spawn->unkE + spawn->unk6;
            D_800B4E24_roomModels[spawn->unkC].posY = D_8013DCE0_bobbingBody.shape.y;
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

// Room 0x5C (D_800AF948_mechanismTables).
MechanismHandler D_8013DB30[] = {
    { RiseOnActor_Init_8008F040, RiseOnActor_Update_8008F19C, 0 },
    { Mechanism_RandomMonkeysInit_8013D5C0, Mechanism_RandomMonkeysUpdate_8013D7E8, 0 },
    { FloorSwitch_Init_80090684, FloorSwitch_Update_80090740, 0 },
    { (s32 (*)(Mechanism *))Mechanism_DefaultInit_80090FA0, Mechanism_HideOnTriggerUpdate_8013D0B4, 0 },
    { Mechanism_ShowOnTriggerInit_8013D158, Mechanism_ShowOnTriggerUpdate_8013D208, 0 },
    { Mechanism_CaughtCountModels_8013D000, Mechanism_CaughtCountModels_8013D000, 0 },
    { MessageObj_Init_80091140, MessageObj_Update_80091258, 0 },
    { 0 },
};

// Room 0x5D (D_800AF948_mechanismTables).
MechanismHandler D_8013DB90[] = {
    { RiseOnActor_Init_8008F040, RiseOnActor_Update_8008F19C, 0 },
    { TouchSwitch_Init_80090450, TouchSwitch_Update_800905E0, 0 },
    { MessageObj_Init_80091140, MessageObj_Update_80091258, 0 },
    { (s32 (*)(Mechanism *))Mechanism_DefaultInit_80090FA0, Mechanism_ZakoKillTriggerUpdate_8013D8A8, 0 },
    { 0 },
};

// Room 0x5E (D_800AF948_mechanismTables).
MechanismHandler D_8013DBCC[] = {
    { RiseOnActor_Init_8008F040, RiseOnActor_Update_8008F19C, 0 },
    { FloorSwitch_Init_80090684, FloorSwitch_Update_80090740, 0 },
    { (s32 (*)(Mechanism *))Mechanism_DefaultInit_80090FA0, Mechanism_ZakoKillTriggerUpdate_8013D8A8, 0 },
    { MessageObj_Init_80091140, MessageObj_Update_80091258, 0 },
    { 0 },
};

// Room 0x5F (D_800AF948_mechanismTables).
MechanismHandler D_8013DC08[] = {
    { RiseOnActor_Init_8008F040, RiseOnActor_Update_8008F19C, 0 },
    { Mechanism_MoveStepsInit_800917E4, Mechanism_MoveStepsUpdate_8009184C, 0 },
    { TouchSwitch_Init_80090450, TouchSwitch_Update_800905E0, 0 },
    { Breakable_Init_80091438, (s32 (*)(Mechanism *))Breakable_Update_800914CC, 0 },
    { MessageObj_Init_80091140, MessageObj_Update_80091258, 0 },
    { 0 },
};

// Room 0x60 (D_800AF948_mechanismTables).
MechanismHandler D_8013DC50[] = {
    { RiseOnActor_Init_8008F040, RiseOnActor_Update_8008F19C, 0 },
    { MessageObj_Init_80091140, MessageObj_Update_80091258, 0 },
    { 0 },
};

// Room 0x61 (D_800AF948_mechanismTables).
MechanismHandler D_8013DC74[] = {
    { RiseOnActor_Init_8008F040, RiseOnActor_Update_8008F19C, 0 },
    { FloorSwitch_Init_80090684, FloorSwitch_Update_80090740, 0 },
    { MessageObj_Init_80091140, MessageObj_Update_80091258, 0 },
    { 0 },
};

// Room 0x62 (D_800AF948_mechanismTables).
MechanismHandler D_8013DCA4[] = {
    { RiseOnActor_Init_8008F040, RiseOnActor_Update_8008F19C, 0 },
    { Mechanism_BobbingBodyInit_8013D8F8, Mechanism_BobbingBodyUpdate_8013D9D4, 0 },
    { MessageObj_Init_80091140, MessageObj_Update_80091258, 0 },
    { 0 },
};
