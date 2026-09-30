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
s32 Gimmick_RideLiftUpdate_80141494(Ctrl *e) {
    s16 idx;
    RoomObj *obj;

    idx = e->unk04;
    obj = &D_800EC410_game.roomObjs[idx];

    switch (e->unk02) {
    case 0:
        if ((D_800EC2F8_playerFloorObj == idx) && (e->unk06 == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            e->unk06 = 1;
            e->unk02 = 1;
            e->unk12 = obj->x;
            e->unk14 = obj->y;
            e->unk16 = obj->z;
            if (e->unk0A >= 0) {
                Gimmick_StartLinked_8014173C(e->unk0A, 1);
            }
            D_80142320_liftLoopSE = Sound_PlayLooped_800879B8(0, 0xB3);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (e->unk06 != 0)) {
            e->unk06 = 0;
        }
        break;
    case 1:
        if (e->unk10 >= 0) {
            Gimmick_CarryLinked_80094C4C(e->unk10, obj, &e->unk12);
        }
        if (obj->unk32 >= ((e->unk0C * 2) + 1)) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            e->unk02 = 2;
            if (e->unk08 >= 0) {
                Sound_PlaySEAt_80087AF8(e->unk08, obj);
            }
            e->unk06 = (D_800EC2F8_playerFloorObj == e->unk04);
            Sound_StopSE_80088144(0xB3, D_80142320_liftLoopSE);
        } else {
            Sound_SetSEPosVolume_80087C0C(0xB3, D_80142320_liftLoopSE, 0x1000, obj);
        }
        break;
    case 2:
        if ((D_800EC2F8_playerFloorObj == idx) && (e->unk06 == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            e->unk02 = 3;
            e->unk06 = 1;
            e->unk12 = obj->x;
            e->unk14 = obj->y;
            e->unk16 = obj->z;
            if (e->unk0A >= 0) {
                Gimmick_StartLinked_8014173C(e->unk0A, 3);
            }
            D_80142320_liftLoopSE = Sound_PlayLooped_800879B8(0, 0xB3);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (e->unk06 != 0)) {
            e->unk06 = 0;
        }
        break;
    case 3:
        if (e->unk10 >= 0) {
            Gimmick_CarryLinked_80094C4C(e->unk10, obj, &e->unk12);
        }
        if (obj->unk32 == 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            e->unk02 = 0;
            if (e->unk08 >= 0) {
                Sound_PlaySEAt_80087AF8(e->unk08, obj);
            }
            e->unk06 = (D_800EC2F8_playerFloorObj == e->unk04);
            Sound_StopSE_80088144(0xB3, D_80142320_liftLoopSE);
        } else {
            Sound_SetSEPosVolume_80087C0C(0xB3, D_80142320_liftLoopSE, 0x1000, obj);
        }
        break;
    }
    return 0;
}
