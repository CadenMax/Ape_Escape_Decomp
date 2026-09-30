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
extern u8 D_800E69C8_camRadarView;

extern s32 Vec_Length_80046638(s32, s32, s32);
extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);

s32 Gimmick_ShuttleUpdate_8013EDD0(Obj *arg0) {
    RoomObj *ent;
    SVECTOR pos;
    s32 t;

    ent = &D_800EC410_game.roomObjs[arg0->index];
    switch (arg0->state) {
    case 0:
        if (ent->unk32 >= arg0->unkA * 2 + 1) {
            t = -ent->unk2A;
            ent->unk2A = t;
            arg0->state = 2;
        }
        break;
    case 2:
        if (ent->unk32 == 1) {
            t = -ent->unk2A;
            ent->unk2A = t;
            arg0->state = 0;
        }
        break;
    }
    if (D_800EC410_game.exitReason.b == 0x18 || D_800E69C8_camRadarView == 1) {
        pos = D_800EC410_game.cameraEye;
    } else {
        pos.vx = D_800EC2A0_player.posX;
        pos.vy = D_800EC2A0_player.posY;
        pos.vz = D_800EC2A0_player.posZ;
    }
    if (Vec_Length_80046638(pos.vx - ent->x, pos.vy - ent->y, pos.vz - ent->z) < 0x1800) {
        if (arg0->unk16 < 0) {
            arg0->unk16 = Sound_PlayLooped_800879B8(1, 0x7D);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7D, arg0->unk16, 0x1800, ent);
        }
    } else if (arg0->unk16 >= 0) {
        Sound_StopSE_80088144(0x7D, arg0->unk16);
        arg0->unk16 = -1;
    }
    return 0;
}
