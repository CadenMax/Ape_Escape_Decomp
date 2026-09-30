#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ent {
    char pad0[2];
    s16 unk2;
    s16 unk4;
    u16 unk6;
    char pad8[2];
    s16 unkA;
    s16 unkC;
} Ent;

typedef struct Blk {
    char pad0[0x34];
    s32 unk34;
    s32 unk38;
} Blk;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern Player D_800EC2A0_player;
extern Blk D_800E7940_rideCar;
extern s16 D_800B4E70[2];
extern s16 D_801434C0_rollSEA[2];
extern s16 D_801434C4_rollSEB[2];
extern s16 D_801434C8_boardSE[2];

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 Sound_PlayLoopedTracked_80088590(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void SpecterLand_RideStop_801402D8(RoomObj *);
extern void SpecterLand_RideStopSounds_801402F8(void);
extern void Player_SetMode_8007B3D4(s32);

s32 Gimmick_RideTripUpdate_80140D18(Ent *e) {
    RoomObj *s;
    s16 idx;

    idx = e->unk4;
    s = &D_800EC410_game.roomObjs[idx];

    switch (e->unk2) {
    case 0:
        if (D_800EC2F8_playerFloorObj == idx) {
            D_800EC410_game.playerMode = 2;
            s->unk36 = 0;
            s->flags = (s->flags & 0xFFF0) | 2;
            e->unk2 = 1;
            D_801434C8_boardSE[0] = Sound_PlayLooped_800879B8(0, 0xAC);
            D_801434C8_boardSE[1] = 1;
            D_801434C0_rollSEA[0] = Sound_PlayLoopedTracked_80088590(0, 0x50AD);
            D_801434C0_rollSEA[1] = 1;
            D_801434C4_rollSEB[0] = Sound_PlayLoopedTracked_80088590(0, 0x50AE);
            D_801434C4_rollSEB[1] = 1;
            D_800B4E70[0] = 0x1000;
            D_800B4E70[1] = 0x1000;
            D_800E7940_rideCar.unk34 = 0;
            D_800E7940_rideCar.unk38 = 0;
            e->unk6 = 0;
        }
        break;
    case 1:
        e->unk6 = e->unk6 + 1;
        if ((s16)e->unk6 >= 0x21) {
            Sound_StopSE_80088144(0xAC, D_801434C8_boardSE[0]);
            D_801434C8_boardSE[1] = 0;
            D_801434C8_boardSE[0] = -1;
            e->unk2 = 2;
        }
        break;
    case 2:
        if (s->unk22 == e->unkA + e->unkC) {
            e->unk2 = 3;
            SpecterLand_RideStop_801402D8(s);
            SpecterLand_RideStopSounds_801402F8();
            Player_SetMode_8007B3D4(0);
            D_800EC2A0_player.posX = s->x;
            D_800EC2A0_player.posY = s->y - s->sizeY;
            D_800EC2A0_player.posZ = s->z;
            D_800EC2A0_player.moveX = 0;
            D_800EC2A0_player.moveY = 0;
            D_800EC2A0_player.moveZ = 0;
        }
        break;
    case 3:
        if (D_800EC2F8_playerFloorObj != idx) {
            e->unk2 = 0;
        }
        break;
    }
    return 0;
}
