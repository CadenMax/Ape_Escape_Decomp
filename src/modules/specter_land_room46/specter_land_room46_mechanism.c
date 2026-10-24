// specter_land_room46_mechanism.c: Specter Land room 0x46's mechanisms (the boss gate), 0x8013D000-0x8013D3EC,
// Mechanism_BossGateInit_8013D000 .. Mechanism_ZoneModelSwapUpdate_8013D2A0 in address order (3 functions). One of
// the developers' original files, recovered from the link layout: it opens the module, at its load address; its
// object's data (0x8013D3EC-0x8013D440) follows, and this linker puts each object's data right behind its code, so
// the data closes the object (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 1 of its function
// starts could begin an object unseen (16-aligned, no padding before it); it shows nothing either way, so it is one
// file as far as the layout shows. The file name is ours: no string in the module names a source file. One setting
// builds the whole file: GCC 2.8.1 -O2 -G0 with gas.
#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"
#include "player.h"

typedef struct Obj8013D2A0 {
    s16 unk0;
    s16 state;                          // Mechanism.state (1 while Spike is in the box)
    s32 unk4;
    s32 unk8;
    s16 model;                          // room model swapped (D_800B4E24_roomModels index)
    s16 mesh1;                          // mesh bound in state 1 (Spike inside the box)
    s16 mesh0;                          // mesh bound in state 0 (Spike left the box)
    s16 unk12;
} Obj8013D2A0;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s32 D_800EC2C4_playerPosX;
extern u16 D_800E6A7E_zako0Status;
extern Player D_800EC2A0_player;

extern void Sound_SetBGMVolume_80086488(s32, s32);
extern void Cutscene_Request_8009B890(s32);
extern s32 Cutscene_IsActive_8009B880(void);
extern void SpecterLand_Room46Boss_StartFight_8013EEB8(void);
extern void Sound_StopAndUnload_800870A8(s32);
extern void RoomModel_BindFromTable_80015CE8(void *, s16);

s32 Mechanism_BossGateInit_8013D000(Mechanism *e) {
    RoomObj *obj;
    s16 model;

    e->unk6 = 0;
    e->state = e->unk8;
    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags |= 0x8000;
    model = e->unkC;
    if (model >= 0) {
        D_800B4E24_roomModels[model].areaMask = 0;
    }

    return 0;
}

// Shows its object and plays cutscene 7 when Spike reaches x >= -0x1BF, then starts the boss when the cutscene ends (state 2 does the same without the cutscene); hides the object, calls Sound_StopAndUnload(2) and plays cutscene 8 when the boss sets D_800E6A7E_zako0Status = 1 (end of its death sequence).
s32 Mechanism_BossGateUpdate_8013D06C(Mechanism *e) {
    RoomObj *obj;

    switch (e->state) {
    case 0:
        if (D_800EC2C4_playerPosX >= -0x1BF) {
            e->state = 1;
            e->unk6 = 0;
            obj = &D_800EC410_game.roomObjs[e->roomObj];
            obj->flags &= 0x7FFF;

            if (e->unkC >= 0) {
                D_800B4E24_roomModels[e->unkC].areaMask = 0xFFFF;
            }

            Sound_SetBGMVolume_80086488(2, 0x28);
            Cutscene_Request_8009B890(7);
        }
        break;
    case 1:
        if (Cutscene_IsActive_8009B880() == 0) {
            Sound_SetBGMVolume_80086488(0, 0);
            e->state = 3;
            SpecterLand_Room46Boss_StartFight_8013EEB8();
        }
        break;
    case 2:
        if (D_800EC2C4_playerPosX >= -0x1BF) {
            e->state = 3;
            obj = &D_800EC410_game.roomObjs[e->roomObj];
            obj->flags &= 0x7FFF;

            if (e->unkC >= 0) {
                D_800B4E24_roomModels[e->unkC].areaMask = 0xFFFF;
            }

            SpecterLand_Room46Boss_StartFight_8013EEB8();
        }
        break;
    case 3:
        if (D_800E6A7E_zako0Status == 1) {
            e->state = 4;
            obj = &D_800EC410_game.roomObjs[e->roomObj];
            obj->flags |= 0x8000;

            if (e->unkC >= 0) {
                D_800B4E24_roomModels[e->unkC].areaMask = 0;
            }

            Sound_StopAndUnload_800870A8(2);
            Cutscene_Request_8009B890(8);
        }
        break;
    case 4:
        if (Cutscene_IsActive_8009B880() == 0) {
            e->state = 5;
        }
        break;
    case 5:
        break;
    }

    return 0;
}

s32 Mechanism_ZoneModelSwapUpdate_8013D2A0(Obj8013D2A0 *self) {
    s16 state;
    s32 x;
    s32 y;
    s32 z;

    state = self->state;
    switch (state) {
    case 0:
        x = D_800EC2A0_player.posX - 0x620;
        if (x < 0) {
            x = -x;
        }

        if (x < 0x3A0) {
            y = D_800EC2A0_player.posY + 0xA00;
            if (y < 0) {
                y = -y;
            }

            if (y < 0x100) {
                z = D_800EC2A0_player.posZ + 0xDC0;
                if (z < 0) {
                    z = -z;
                }

                if (z < 0x1C0) {
                    self->state = 1;
                    RoomModel_BindFromTable_80015CE8((*(u8 **)&D_800B4E24_roomModels) + (self->model << 5), self->mesh1);
                }
            }
        }
        break;
    case 1:
        x = D_800EC2A0_player.posX - 0x620;
        if (x < 0) {
            x = -x;
        }

        if (x < 0x3A0) {
            y = D_800EC2A0_player.posY + 0xA00;
            if (y < 0) {
                y = -y;
            }

            if (y < 0x100) {
                z = D_800EC2A0_player.posZ + 0xDC0;
                if (z < 0) {
                    z = -z;
                }

                if (z < 0x1C0) {
                    break;
                }
            }
        }

        self->state = 0;
        RoomModel_BindFromTable_80015CE8((*(u8 **)&D_800B4E24_roomModels) + (self->model << 5), self->mesh0);
        break;
    }

    return 0;
}
