#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct Obj {
    s16 type;                           // Mechanism.type
    s16 state;
    s16 index;
} Obj;

typedef struct Effect {
    s32 type;
    s32 x;
    s32 y;
    s32 z;
    s32 r;                              // trigger zone r (Room_CheckTriggerZones Zone.r): distance limit when checked with mode 0; 0x800 here
    s32 hx;                             // trigger zone hx (Zone.hx): half size x of box zones; type-0 zones (this one, 0x200) use it as the distance limit when checked with mode != 0
    s32 hy;                             // trigger zone hy (Zone.hy): half size y of box zones; unread for the type-0 zone set here
    s32 hz;                             // trigger zone hz (Zone.hz): half size z of box zones; unread for the type-0 zone set here
    s32 room;                           // destination room (0x56)
    s32 entrance;                       // entrance in the destination room (0)
} Effect;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern s16 D_800EC2F8_playerFloorObj;
extern u16 D_800E6A7E_zako0Status;

extern void Sound_SetBGMVolume_80086488(s32, s32);
extern void Cutscene_Request_8009B890(s32);
extern s32 Cutscene_IsActive_8009B880(void);
extern void SpecterLand_Room53Boss_Activate_8013FC74(void);
extern void Player_SetMode_8007B3D4(s32);
extern void Game_Transition_8005D130(s32, s32, s32);

// State 3 calls Game_Transition(0x1F): Game_InGame turns exit reason 31 into game mode 0x1A with cutscene 8 (SFIN_D2). Nothing here sets state 4 (it comes from the entry's initial state unk8, or Mechanism_Signal 9 with value 3); once no cutscene is active it turns the first type-3 trigger zone into a type-0 zone at Spike's position that leads to room 0x56, entrance 0.
s32 Mechanism_BossTriggerUpdate_801414F8(Obj *self) {
    Effect *e;
    s32 i, n;
    Effect *list;

    switch (self->state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == self->index) {
            self->state = 1;
            Sound_SetBGMVolume_80086488(2, 0x28);
            Cutscene_Request_8009B890(9);
        }
        break;
    case 1:
        if (Cutscene_IsActive_8009B880() == 0) {
            Sound_SetBGMVolume_80086488(0, 0);
            self->state = 3;
            SpecterLand_Room53Boss_Activate_8013FC74();
        }
        break;
    case 2:
        if (D_800EC2F8_playerFloorObj == self->index) {
            self->state = 3;
            SpecterLand_Room53Boss_Activate_8013FC74();
        }
        break;
    case 3:
        if (D_800E6A7E_zako0Status == 1) {
            self->state = 5;
            Player_SetMode_8007B3D4(0xB);
            Game_Transition_8005D130(0x1F, D_800EC410_game.room, D_800EC410_game.entrance);
        }
        break;
    case 4:
        if (Cutscene_IsActive_8009B880() == 0) {
            self->state = 5;
            Sound_SetBGMVolume_80086488(0, 0);
            Player_SetMode_8007B3D4(0xB);
            n = D_800EC410_game.triggerZoneCount;
            list = D_800EC410_game.triggerZones;

            for (i = 0; i < n; i++) {
                e = &list[i];
                if (e->type == 3) {
                    e->type = 0;
                    e->x = D_800EC2A0_player.posX;
                    e->y = D_800EC2A0_player.posY;
                    e->z = D_800EC2A0_player.posZ;
                    e->r = 0x800;
                    e->hx = 0x200;
                    e->hy = 0x200;
                    e->hz = 0x200;
                    e->room = 0x56;
                    e->entrance = 0;
                    break;
                }
            }
        }
        break;
    case 5:
        break;
    }

    return 0;
}
