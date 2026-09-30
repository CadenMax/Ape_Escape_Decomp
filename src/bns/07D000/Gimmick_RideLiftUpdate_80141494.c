#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} Ctrl;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern void *D_80142320_liftLoopSE;

extern void Gimmick_CarryLinked_80094C4C(s32, RoomObj *, s16 *);
extern void Gimmick_StartLinked_8014173C(s32, s32);
extern void *Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Sound_StopSE_80088144(s32, void *);
extern void Sound_SetSEPosVolume_80087C0C(s32, void *, s32, RoomObj *);

// Two-way path platform: each new step by Spike (D_800EC2F8_playerFloorObj = player.unk58) sends it to the other end (state 0 -> 1 -> 2 -> 3 -> 0).
s32 Gimmick_RideLiftUpdate_80141494(Ctrl *arg0) {
    s16 idx;
    RoomObj *act;

    idx = arg0->unk04;
    act = &D_800EC410_game.roomObjs[idx];

    switch (arg0->unk02) {
    case 0:
        if ((D_800EC2F8_playerFloorObj == idx) && (arg0->unk06 == 0)) {
            act->flags = (act->flags & 0xFFF0) | 2;
            arg0->unk06 = 1;
            arg0->unk02 = 1;
            arg0->unk12 = act->x;
            arg0->unk14 = act->y;
            arg0->unk16 = act->z;
            if (arg0->unk0A >= 0) {
                Gimmick_StartLinked_8014173C(arg0->unk0A, 1);
            }
            D_80142320_liftLoopSE = Sound_PlayLooped_800879B8(0, 0xB3);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (arg0->unk06 != 0)) {
            arg0->unk06 = 0;
        }
        break;
    case 1:
        if (arg0->unk10 >= 0) {
            Gimmick_CarryLinked_80094C4C(arg0->unk10, act, &arg0->unk12);
        }
        if (act->unk32 >= ((arg0->unk0C * 2) + 1)) {
            act->flags = (act->flags & 0xFFF0) | 1;
            arg0->unk02 = 2;
            if (arg0->unk08 >= 0) {
                Sound_PlaySEAt_80087AF8(arg0->unk08, act);
            }
            arg0->unk06 = (D_800EC2F8_playerFloorObj == arg0->unk04);
            Sound_StopSE_80088144(0xB3, D_80142320_liftLoopSE);
        } else {
            Sound_SetSEPosVolume_80087C0C(0xB3, D_80142320_liftLoopSE, 0x1000, act);
        }
        break;
    case 2:
        if ((D_800EC2F8_playerFloorObj == idx) && (arg0->unk06 == 0)) {
            act->flags = (act->flags & 0xFFF0) | 2;
            arg0->unk02 = 3;
            arg0->unk06 = 1;
            arg0->unk12 = act->x;
            arg0->unk14 = act->y;
            arg0->unk16 = act->z;
            if (arg0->unk0A >= 0) {
                Gimmick_StartLinked_8014173C(arg0->unk0A, 3);
            }
            D_80142320_liftLoopSE = Sound_PlayLooped_800879B8(0, 0xB3);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (arg0->unk06 != 0)) {
            arg0->unk06 = 0;
        }
        break;
    case 3:
        if (arg0->unk10 >= 0) {
            Gimmick_CarryLinked_80094C4C(arg0->unk10, act, &arg0->unk12);
        }
        if (act->unk32 == 1) {
            act->flags = (act->flags & 0xFFF0) | 1;
            arg0->unk02 = 0;
            if (arg0->unk08 >= 0) {
                Sound_PlaySEAt_80087AF8(arg0->unk08, act);
            }
            arg0->unk06 = (D_800EC2F8_playerFloorObj == arg0->unk04);
            Sound_StopSE_80088144(0xB3, D_80142320_liftLoopSE);
        } else {
            Sound_SetSEPosVolume_80087C0C(0xB3, D_80142320_liftLoopSE, 0x1000, act);
        }
        break;
    }
    return 0;
}
