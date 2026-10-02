#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 delayFrames;                    // frames between being stood on and the drop
    s16 fallAccel;                      // added to the fall speed (unk6) per frame
    s16 fallEndSpeed;                   // state 2 ends once the per-frame drop unk6 (added to y each frame) passes this: collision off (flags bit 15), y back to baseY, model areaMask 0
    s16 resetDist;                      // the floor re-arms (state 0) once the player is farther than this from it (func_800303E0 of the squared 3D distance)
} Ctrl;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern Player D_800EC2A0_player;
extern RoomModel *D_800B4E24_roomModels;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s32 func_800303E0(s32);

// Once Spike stands on its object it waits delayFrames frames (SE 0xB1), falls (speed unk6 grows by fallAccel per frame until it
// passes fallEndSpeed), then hides; it comes back once Spike is further than resetDist away. In room 0x21 its 17 entries
// (delayFrames = 2, resetDist = 0x19CE-0x1D52) are the ice bridge of that room's letter (message 62, PAL .bin 0x2B9AF5 / 0x2B9B42):
// get over quickly before the ice breaks under your feet.
s32 Gimmick_FallingFloorUpdate_80140730(Ctrl *ctrl) {
    RoomObj *o = &D_800EC410_game.roomObjs[ctrl->roomObj];
    s32 dx, dy, dz;
    s32 d;
    s16 v;
    u8 unused[8];

    switch (ctrl->state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == ctrl->roomObj) {
            ctrl->state = 1;
            ctrl->unk6 = 0;
        }
        break;
    case 1:
        ctrl->unk6++;
        if (ctrl->delayFrames < ctrl->unk6) {
            ctrl->state = 2;
            ctrl->unk6 = 0;
            Sound_PlaySEAt_80087AF8(0xB1, o);
        }
        break;
    case 2:
        ctrl->unk6 += ctrl->fallAccel;
        if (ctrl->fallEndSpeed < ctrl->unk6) {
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
        if (ctrl->resetDist < d) {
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
