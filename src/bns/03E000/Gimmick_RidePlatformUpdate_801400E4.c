#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 state;
    /* 0x04 */ s16 index;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} Obj;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern s16 D_800EC2F8_playerFloorObj;

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Gimmick_RidePlatformStepPath_80140368(RoomObj *);

// D_800EC2F8_playerFloorObj is player.unk58, the room object Spike stands on.
s32 Gimmick_RidePlatformUpdate_801400E4(Obj *g) {
    RoomObj *obj;
    s16 idx;

    idx = g->index;
    obj = &D_800EC410_game.roomObjs[idx];

    switch (g->state) {
    case 0:
        if (D_800EC2A0_player.posY >= -0xBFF && D_800EC2A0_player.posZ >= -0x1FFF) {
            g->state = 2;
            while (obj->unk32 < g->unkC * 2 + 1) {
                Gimmick_RidePlatformStepPath_80140368(obj);
            }
        } else if ((D_800EC2F8_playerFloorObj == g->index) && (g->unk6 == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            g->unk6 = 1;
            g->state = 1;
            Sound_PlaySEAt_80087AF8(0x80, obj);
            g->unk16 = Sound_PlayLooped_800879B8(0, 0x7C);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (g->unk6 != 0)) {
            g->unk6 = 0;
        }
        break;
    case 1:
        if (obj->unk32 >= g->unkC * 2 + 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            g->state = 2;
            Sound_PlaySEAt_80087AF8(0x80, obj);
            Sound_StopSE_80088144(0x7C, g->unk16);
            g->unk6 = (D_800EC2F8_playerFloorObj == g->index);
        }
        break;
    case 2:
        if ((D_800EC2F8_playerFloorObj == idx) && (g->unk6 == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            g->state = 3;
            g->unk6 = 1;
            Sound_PlaySEAt_80087AF8(0x80, obj);
            g->unk16 = Sound_PlayLooped_800879B8(0, 0x7C);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (g->unk6 != 0)) {
            g->unk6 = 0;
        }
        break;
    case 3:
        if (obj->unk32 == 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            g->state = 0;
            Sound_PlaySEAt_80087AF8(0x80, obj);
            Sound_StopSE_80088144(0x7C, g->unk16);
            g->unk6 = (D_800EC2F8_playerFloorObj == g->index);
        }
        break;
    }
    return 0;
}
