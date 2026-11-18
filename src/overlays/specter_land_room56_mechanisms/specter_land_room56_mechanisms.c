// specter_land_room56_mechanisms.c: Specter Land room 0x56's mechanisms, 0x80145670-0x80145958,
// Mechanism_Room56BossEventInit_80145670 .. Mechanism_CollisionByStateUpdate_801458D4 in address order (8
// functions). One of the developers' original files, recovered from the link layout: after data at the overlay
// start; it runs to the end of the overlay's code, where the data begins (build/tu-map/bns.tsv). Every object starts
// 16-aligned here, so only 2 of its function starts could begin an object unseen (16-aligned, no padding before
// them); none of them shows anything either way, so it is one file as far as the layout shows. The file name is
// ours: no string in the overlay names a source file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 with gas.
#include "ctx.h"
#include "roomobj.h"
#include "game.h"
#include "roommodel.h"
#include "sound.h"
#include "zako.h"

extern void SpecterLand_Room56Boss_StartFight_80140A20(void);

// Mechanism_Room56BossEventUpdate_80145684's states, from the code (not seen at work: in the one saved phase-2 scene it
// reads 5 on every row, its start state unk8 being 4). 0 and 2 both start the fight (read alike) and 1 does nothing,
// as ROOM56BOSSEVENT_DONE does: 0, 1 and 2 stay numbers.
#define ROOM56BOSSEVENT_FIGHT 3         // waits for the boss's zako slot 0 status to read 1, then asks for cutscene 0xB
#define ROOM56BOSSEVENT_CUTSCENE_WAIT 4 // waits for no cutscene to be running, then asks for the stage clear
#define ROOM56BOSSEVENT_DONE 5          // after the stage clear request: nothing more

// The floor-section mirror entries 1-3 (Mechanism_ZeroState), one per floor section: the boss sets their state through
// Mechanism_Signal command 9 to its argument + 1; from the code the readers take the argument's bit 0 as "models
// hidden" (ModelOnState reads 2 and 4) and bit 1 as "collision off" (CollisionByState reads 3 and 4). Seen in RAM in
// the saved phase-2 scene (StartFight not called), Spike freed by RAM writes (player mode, input lock, freeze flags and
// Player.state written 0 at load and again 2 VSyncs later) and placed on the centre section by a RAM write at load, the
// camera held by hand, cookies held at 5 by hand, no input. Only entry 1 (the centre section) changed; entries 2 and 3
// read 1 on every row, and entry 1 read 1 (models shown, collision on) up to the break, in the other half of each blink
// below and from the section's return to the record's end. Spike, standing on it, fell when it broke (player state
// 0x24), then went 0x4D and 0x2B in turn four times, thrown up (what did it was not told apart).
#define ROOM56_FLOORMIRROR_HIDDEN 2     // while the section broke (98 VSyncs, from the row the boss's beam slot 0
                                        // read ROOM56_BEAM_ENDED): 2-row spells (25) between 2-row spells of 1, the
                                        // watching ModelOnState entries' room models hidden (areaMask 0) in them,
                                        // collision kept
#define ROOM56_FLOORMIRROR_NO_COLLISION 3 // while the section came back (60 VSyncs): 2-row spells (14) between 2-row
                                        // spells of ROOM56_FLOORMIRROR_GONE, the models shown (areaMask 0xFFFF) in
                                        // them, the watching CollisionByState entries' room objects' collision off
#define ROOM56_FLOORMIRROR_GONE 4       // from the row the section broke, 364 VSyncs (its 360 broken and the first 4
                                        // of its return), then the 2-row spells above until it was whole: models
                                        // hidden and collision off (room object flags bit 15)

// The ModelOnState and CollisionByState entries' own state, from the code: their inits write 0 and their updates act
// only in it. Nothing else writes these entries' state: the boss's Mechanism_Signal command 9 writes only the
// mirror entries 1-3, and in the load printouts of the room's three saved scenes (its only placement) no entry names
// entries 4-35 in a field it uses as an entry index (entry 0's unk8, 4 or 5, is its start state).
#define MODELONSTATE_FOLLOW 0           // shows or hides its room model as its watched mirror entry says
#define COLLISIONBYSTATE_FOLLOW 0       // turns its room object's collision off or on as its watched mirror entry says

s32 Mechanism_Room56BossEventInit_80145670(Mechanism *e) {
    e->unk6 = 0;
    e->state = e->unk8;
    return 0;
}

// Room 0x56 event: starts the boss fight at once, then cutscene 0xB once D_800E6A7E_zako0Status is 1, then Game_Transition(0x12).
s32 Mechanism_Room56BossEventUpdate_80145684(Mechanism *ev) {
    switch (ev->state) {
    case 0:
    case 2:
        ev->state = ROOM56BOSSEVENT_FIGHT;
        SpecterLand_Room56Boss_StartFight_80140A20();
        break;
    case ROOM56BOSSEVENT_FIGHT:
        if (D_800E6A7E_zako0Status == 1) {
            ev->state = ROOM56BOSSEVENT_CUTSCENE_WAIT;
            Sound_StopAndUnload_800870A8(SOUND_UNLOAD_NONE);
            Cutscene_Request_8009B890(0xB);
        }
        break;
    case ROOM56BOSSEVENT_CUTSCENE_WAIT:
        if (Cutscene_IsActive_8009B880() == CUTSCENEREQ_NONE) {
            ev->state = ROOM56BOSSEVENT_DONE;
            Game_Transition_8005D130(TRANSITION_STAGE_CLEAR, D_800EC410_game.room, D_800EC410_game.entrance);
        }
        break;
    case 1:
    case ROOM56BOSSEVENT_DONE:
        break;
    }

    return 0;
}

s32 Mechanism_ZeroStateInit_80145750(Mechanism *e) {
    e->state = 0;
    e->unk6 = 0;
    return 0;
}

s32 Mechanism_EmptyUpdate_80145760(void) {
    return 0;
}

s32 Mechanism_ModelOnStateInit_80145768(Mechanism *e) {
    e->state = MODELONSTATE_FOLLOW;
    e->unk6 = 0;
    return 0;
}

// While its own state is 0: hides room model unkC (areaMask 0) while spawn entry unk8 is in state 2 or 4;
// otherwise shows it (areaMask 0xFFFF) with mesh unkE, or unk10 when spawn entry unk12 is in state 2 or 4.
s32 Mechanism_ModelOnStateUpdate_80145778(Mechanism *e) {
    Mechanism *src = &D_800EC410_game.mechanisms[e->unk8];

    if (e->state == MODELONSTATE_FOLLOW) {
        if (src->state == ROOM56_FLOORMIRROR_HIDDEN || src->state == ROOM56_FLOORMIRROR_GONE) {
            if (e->unkC >= 0) {
                D_800B4E24_roomModels[e->unkC].areaMask = 0;
            }
        } else {
            if (e->unkC >= 0) {
                D_800B4E24_roomModels[e->unkC].areaMask = 0xFFFF;
            }

            RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[e->unkC], e->unkE);

            if (e->unk10 >= 0) {
                src = &D_800EC410_game.mechanisms[e->unk12];
                if (src->state == ROOM56_FLOORMIRROR_HIDDEN || src->state == ROOM56_FLOORMIRROR_GONE) {
                    RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[e->unkC], e->unk10);
                }
            }
        }
    }

    return 0;
}

s32 Mechanism_CollisionByStateInit_801458C4(Mechanism *e) {
    e->state = COLLISIONBYSTATE_FOLLOW;
    e->unk6 = 0;
    return 0;
}

// While its own state is 0: collision off (roomObj flags bit 15) while spawn entry unk8 is in state 3 or 4, on otherwise.
s32 Mechanism_CollisionByStateUpdate_801458D4(Mechanism *e) {
    Mechanism *src = &D_800EC410_game.mechanisms[e->unk8];
    RoomObj *obj = &D_800EC410_game.roomObjs[e->roomObj];

    if (e->state == COLLISIONBYSTATE_FOLLOW) {
        if (src->state == ROOM56_FLOORMIRROR_NO_COLLISION || src->state == ROOM56_FLOORMIRROR_GONE) {
            obj->flags |= ROOMOBJ_FLAG_NO_COLLISION;
        } else {
            obj->flags &= ~ROOMOBJ_FLAG_NO_COLLISION;
        }
    }

    return 0;
}
