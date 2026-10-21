#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

typedef struct Arg {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state: 0 at angle 0 (waits for touchBox0), 1 turning to 0x400, 2 at 0x400 (waits for touchBox400), 3 turning back to 0
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 angle;                          // rotation of both models (RoomModel_RotateByDir angle): Init sets 0 or 0x400; state 1 applies it then adds 0x20 per frame until it passes 0x400 (left at 0x420), state 3 applies it then subtracts 0x20 until it goes below 0 (left at -0x20); a touch resets it to 0 / 0x400
    s16 dir;                            // direction for RoomModel_RotateByDir (picks the rotation axis/sign)
    s16 unkA;                           // start position: 0 = state 0 at angle 0, else state 2 at angle 0x400; it is the saved state that Mechanisms_RestoreStates_8005AF6C writes back on re-entry (seen in PCSX-Redux, in-game tests round 14)
    s16 box0;                           // room object with collision on only at angle 0 (state 0; Init mode 1); collision off (flags bit 15) from the start of the turn to 0x400 until the turn back ends
    s16 box400;                         // room object with collision on only at angle 0x400 (state 2); collision off (flags bit 15) at angle 0 and during both turns
    s16 touchBox0;                      // room object whose contact (RoomObj.contact >= 0) in state 0 starts the turn to 0x400 (SE 0x80); collision on only at angle 0, like box0
    s16 touchBox400;                    // room object whose contact (RoomObj.contact >= 0) in state 2 starts the turn back to 0 (SE 0x80); collision on only at angle 0x400, like box400
    s16 model;                          // first room model turned (RoomModel_RotateByDir idx, D_800B4E24_roomModels index)
    s16 model2;                         // second room model turned with the same dir and angle (the Mechanism.unk16 slot)
} Arg;

extern void RoomModel_RotateByDir_80091CE4(s16, s16, s16);

s32 Mechanism_FlipPoleInit_80140C78(Arg *pole) {
    s16 idx;
    RoomObj *obj;

    if (pole->unkA == 0) {
        pole->state = 0;
        idx = pole->box0;
        if (idx >= 0) {
            obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + idx * 0x38);
            obj->flags = (obj->flags & 0xFFF0) | 1;
        }

        idx = pole->box400;
        if (idx >= 0) {
            obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + idx * 0x38);
            obj->flags |= 0x8000;
        }

        idx = pole->touchBox0;
        if (idx >= 0) {
            obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + idx * 0x38);
            obj->flags = (obj->flags & 0xFFF0) | 1;
        }

        idx = pole->touchBox400;
        if (idx >= 0) {
            obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + idx * 0x38);
            obj->flags |= 0x8000;
        }

        pole->angle = 0;
    } else {
        pole->state = 2;
        idx = pole->box0;
        if (idx >= 0) {
            obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + idx * 0x38);
            obj->flags |= 0x8000;
        }

        idx = pole->box400;
        if (idx >= 0) {
            obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + idx * 0x38);
            obj->flags = (obj->flags & 0xFFF0) | 1;
        }

        idx = pole->touchBox0;
        if (idx >= 0) {
            obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + idx * 0x38);
            obj->flags |= 0x8000;
        }

        idx = pole->touchBox400;
        if (idx >= 0) {
            obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + idx * 0x38);
            obj->flags = (obj->flags & 0xFFF0) | 1;
        }

        pole->angle = 0x400;
        RoomModel_RotateByDir_80091CE4(pole->dir, pole->model, 0x400);
        RoomModel_RotateByDir_80091CE4(pole->dir, pole->model2, pole->angle);
    }

    return 0;
}
