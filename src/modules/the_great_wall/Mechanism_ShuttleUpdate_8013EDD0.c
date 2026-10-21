#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj {
    s16 type;                           // 0x00 Mechanism.type
    s16 state; // 0x02
    s16 index; // 0x04
    s16 unk6; // 0x06
    s16 unk8; // 0x08
    s16 steps;                          // flip point: the run reverses when the box's unk32 step counter reaches steps * 2 + 1
    s16 unkC; // 0x0C
    s16 unkE; // 0x0E
    s16 unk10; // 0x10
    s16 unk12; // 0x12
    s16 unk14; // 0x14
    s16 loopSE;                         // Sound_PlayLooped handle for SE 0x7D, -1 = none
} Obj;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern u8 D_800E69C8_camRadarView;

extern s32 Vec_Length_80046638(s32, s32, s32);
extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);

s32 Mechanism_ShuttleUpdate_8013EDD0(Obj *self) {
    RoomObj *obj;
    SVECTOR pos;
    s32 t;

    obj = &D_800EC410_game.roomObjs[self->index];

    switch (self->state) {
    case 0:
        if (obj->unk32 >= self->steps * 2 + 1) {
            t = -obj->unk2A;
            obj->unk2A = t;
            self->state = 2;
        }
        break;
    case 2:
        if (obj->unk32 == 1) {
            t = -obj->unk2A;
            obj->unk2A = t;
            self->state = 0;
        }
        break;
    }

    if (D_800EC410_game.transitionReq.b == 0x18 || D_800E69C8_camRadarView == 1) {
        pos = D_800EC410_game.cameraEye;
    } else {
        pos.vx = D_800EC2A0_player.posX;
        pos.vy = D_800EC2A0_player.posY;
        pos.vz = D_800EC2A0_player.posZ;
    }

    if (Vec_Length_80046638(pos.vx - obj->x, pos.vy - obj->y, pos.vz - obj->z) < 0x1800) {
        if (self->loopSE < 0) {
            self->loopSE = Sound_PlayLooped_800879B8(1, 0x7D);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7D, self->loopSE, 0x1800, obj);
        }
    } else if (self->loopSE >= 0) {
        Sound_StopSE_80088144(0x7D, self->loopSE);
        self->loopSE = -1;
    }

    return 0;
}
