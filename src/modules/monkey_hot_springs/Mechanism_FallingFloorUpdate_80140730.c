#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 delayFrames;                    // state 1 (stood on) lasts delayFrames + 1 frames before the drop
    s16 fallAccel;                      // added to the fall speed (unk6) per frame
    s16 fallEndSpeed;                   // state 2 ends once the per-frame drop unk6 (added to y each frame) passes this: collision off (flags bit 15), y back to baseY, model areaMask 0
    s16 resetDist;                      // the floor re-arms (state 0) once the player is farther than this from it (SquareRoot0 of the squared 3D distance)
} Ctrl;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern Player D_800EC2A0_player;
extern RoomModel *D_800B4E24_roomModels;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s32 SquareRoot0(s32);

// Once Spike stands on its object (playerFloorObj) it waits delayFrames + 1 frames, plays SE 0xB1 and falls (speed unk6 grows
// by fallAccel per frame until it passes fallEndSpeed), then hides at baseY with collision off; it comes back once Spike is
// further than resetDist away (3D distance). In room 0x21 its 17 entries (delayFrames = 2, resetDist = 0x19CE-0x1D52, read
// from a PCSX-Redux save state of room 0x21) sit in the room that has the letter at PAL .bin 0x2B9AF5 / 0x2B9B42 ("a bridge made of
// ice ahead ... before the ice breaks under your feet"; message 62 = room 0x21's MessageObj entry 24); these entries
// are that bridge: ice blocks over the water that drop away under Spike (seen in PCSX-Redux, in-game tests round 14).
s32 Mechanism_FallingFloorUpdate_80140730(Ctrl *ctrl) {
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
        d = SquareRoot0(dx * dx + dy * dy + dz * dz);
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
