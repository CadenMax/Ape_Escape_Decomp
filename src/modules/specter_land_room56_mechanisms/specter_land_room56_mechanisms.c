// specter_land_room56_mechanisms.c: Specter Land room 0x56's mechanisms, 0x80145670-0x80145958,
// Mechanism_Room56BossEventInit_80145670 .. Mechanism_CollisionByStateUpdate_801458D4 in address order (8
// functions). One of the developers' original files, recovered from the link layout: after data at the module
// start; it runs to the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts
// 16-aligned here, so only 2 of its function starts could begin an object unseen (16-aligned, no padding before
// them); none of them shows anything either way, so it is one file as far as the layout shows. The file name is
// ours: no string in the module names a source file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 with gas.
#include "ctx.h"
#include "roomobj.h"
#include "game.h"
#include "roommodel.h"

typedef struct Arg {
    u8 pad0[0x2];
    s16 state;                          // Mechanism.state
} Arg;

extern Game D_800EC410_game;
extern u16 D_800E6A7E_zako0Status;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_StopAndUnload_800870A8(s32);
extern s32 Cutscene_IsActive_8009B880(void);
extern void Cutscene_Request_8009B890(s32);
extern void SpecterLand_Room56Boss_StartFight_80140A20(void);
extern void Game_Transition_8005D130(s32, s32, s32);
extern void RoomModel_BindFromTable_80015CE8(RoomModel *arg0, s32 arg1);

s32 Mechanism_Room56BossEventInit_80145670(Mechanism *e) {
    e->unk6 = 0;
    e->state = (u16)e->unk8;
    return 0;
}

// Room 0x56 event: starts the boss fight at once, then cutscene 0xB once D_800E6A7E_zako0Status is 1, then Game_Transition(0x12).
s32 Mechanism_Room56BossEventUpdate_80145684(Arg *ev) {
    switch (ev->state) {
    case 0:
    case 2:
        ev->state = 3;
        SpecterLand_Room56Boss_StartFight_80140A20();
        break;
    case 3:
        if (D_800E6A7E_zako0Status == 1) {
            ev->state = 4;
            Sound_StopAndUnload_800870A8(2);
            Cutscene_Request_8009B890(0xB);
        }
        break;
    case 4:
        if (Cutscene_IsActive_8009B880() == 0) {
            ev->state = 5;
            Game_Transition_8005D130(0x12, D_800EC410_game.room, D_800EC410_game.entrance);
        }
        break;
    case 1:
    case 5:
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
    e->state = 0;
    e->unk6 = 0;
    return 0;
}

// While its own state is 0: hides room model unkC (areaMask 0) while spawn entry unk8 is in state 2 or 4;
// otherwise shows it (areaMask 0xFFFF) with mesh unkE, or unk10 when spawn entry unk12 is in state 2 or 4.
s32 Mechanism_ModelOnStateUpdate_80145778(Mechanism *e) {
    Mechanism *src = &D_800EC410_game.mechanisms[e->unk8];

    if (e->state == 0) {
        if (src->state == 2 || src->state == 4) {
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
                if (src->state == 2 || src->state == 4) {
                    RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[e->unkC], e->unk10);
                }
            }
        }
    }

    return 0;
}

s32 Mechanism_CollisionByStateInit_801458C4(Mechanism *e) {
    e->state = 0;
    e->unk6 = 0;
    return 0;
}

// While its own state is 0: collision off (roomObj flags bit 15) while spawn entry unk8 is in state 3 or 4, on otherwise.
s32 Mechanism_CollisionByStateUpdate_801458D4(Mechanism *e) {
    Mechanism *src = &D_800EC410_game.mechanisms[e->unk8];
    RoomObj *obj = &D_800EC410_game.roomObjs[e->roomObj];

    if (e->state == 0) {
        if (src->state == 3 || src->state == 4) {
            obj->flags |= 0x8000;
        } else {
            obj->flags &= 0x7FFF;
        }
    }

    return 0;
}
