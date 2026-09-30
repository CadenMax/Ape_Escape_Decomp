#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct Obj {
    s16 unk0;
    s16 state;
    s16 index;
} Obj;

typedef struct Effect {
    s32 type;
    s32 x;
    s32 y;
    s32 z;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} Effect;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern s16 D_800EC2F8_playerFloorObj;
extern u16 D_800E6A7E_zako0Status;

extern void Sound_SetBGMVolume_80086488(s32, s32);
extern void func_8009B890(s32);
extern s32 Cutscene_IsActive_8009B880(void);
extern void SpecterLand_Boss1_Activate_8013FC74(void);
extern void Player_SetMode_8007B3D4(s32);
extern void Game_Transition_8005D130(s32, s32, s32);

// // Exit reason 31 goes to game mode 0x1A with story scene 8 (SFIN_D2). State 4 is only reached from a saved initial state: it opens a door to room 0x56 at Spike's position.
s32 Gimmick_BossTriggerUpdate_801414F8(Obj *arg0) {
    Effect *e;
    s32 i, n;
    Effect *list;

    switch (arg0->state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == arg0->index) {
            arg0->state = 1;
            Sound_SetBGMVolume_80086488(2, 0x28);
            func_8009B890(9);
        }
        break;
    case 1:
        if (Cutscene_IsActive_8009B880() == 0) {
            Sound_SetBGMVolume_80086488(0, 0);
            arg0->state = 3;
            SpecterLand_Boss1_Activate_8013FC74();
        }
        break;
    case 2:
        if (D_800EC2F8_playerFloorObj == arg0->index) {
            arg0->state = 3;
            SpecterLand_Boss1_Activate_8013FC74();
        }
        break;
    case 3:
        if (D_800E6A7E_zako0Status == 1) {
            arg0->state = 5;
            Player_SetMode_8007B3D4(0xB);
            Game_Transition_8005D130(0x1F, D_800EC410_game.room, D_800EC410_game.entrance);
        }
        break;
    case 4:
        if (Cutscene_IsActive_8009B880() == 0) {
            arg0->state = 5;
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
                    e->unk10 = 0x800;
                    e->unk14 = 0x200;
                    e->unk18 = 0x200;
                    e->unk1C = 0x200;
                    e->unk20 = 0x56;
                    e->unk24 = 0;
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
