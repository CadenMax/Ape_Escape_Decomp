#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Ctrl;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern Player D_800EC2A0_player;
extern RoomModel *D_800B4E24_roomModels;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s32 func_800303E0(s32);

// Once Spike stands on its object it waits unk8 frames (SE 0xB1), falls (speed unk6 grows by unkA per frame until it passes unkC),
// then hides; it comes back once Spike is further than unkE away. In room 0x21 its 17 entries (unk8 = 2,
// unkE = 0x19CE-0x1D52) are the ice bridge of that room's letter (message 62, PAL .bin 0x2B9AF5 / 0x2B9B42):
// get over quickly before the ice breaks under your feet.
s32 Gimmick_FallingFloorUpdate_80140730(Ctrl *ctrl) {
    RoomObj *o = &D_800EC410_game.roomObjs[ctrl->unk4];
    s32 dx, dy, dz;
    s32 d;
    s16 v;
    u8 unused[8];

    switch (ctrl->state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == ctrl->unk4) {
            ctrl->state = 1;
            ctrl->unk6 = 0;
        }
        break;
    case 1:
        ctrl->unk6++;
        if (ctrl->unk8 < ctrl->unk6) {
            ctrl->state = 2;
            ctrl->unk6 = 0;
            Sound_PlaySEAt_80087AF8(0xB1, o);
        }
        break;
    case 2:
        ctrl->unk6 += ctrl->unkA;
        if (ctrl->unkC < ctrl->unk6) {
            ctrl->state = 3;
            ctrl->unk6 = 0;
            o->flags |= 0x8000;
            v = o->baseY;
            o->y = v;
            if (o->model >= 0) {
                D_800B4E24_roomModels[o->model].posY = v;
                D_800B4E24_roomModels[o->model].areaMask = 0;
            }
        } else {
            o->y += ctrl->unk6;
            if (o->model >= 0) {
                D_800B4E24_roomModels[o->model].posY = o->y;
            }
        }
        break;
    case 3:
        dx = D_800EC2A0_player.posX - o->x;
        dy = D_800EC2A0_player.posY - o->y;
        dz = D_800EC2A0_player.posZ - o->z;
        d = func_800303E0(dx * dx + dy * dy + dz * dz);
        if (ctrl->unkE < d) {
            ctrl->state = 0;
            ctrl->unk6 = 0;
            o->flags &= 0x7FFF;
            if (o->model >= 0) {
                D_800B4E24_roomModels[o->model].areaMask = 0xFFFF;
            }
        }
        break;
    }
    return 0;
}
