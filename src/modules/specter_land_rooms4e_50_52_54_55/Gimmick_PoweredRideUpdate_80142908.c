#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Anim {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 timer;                          // frame counter in states 1, 2 and 4
    s16 watchEntry;                     // spawn entry whose state 1 starts state 1 (event camera 0, target triggered, loop SE 0xC0)
    s16 powerFrames;                    // state 1 (loop SE 0xC0) ends, to state 3, once timer passes it: powerFrames + 1 frames
    s16 target;                         // spawn entry triggered when powered
    s16 runFrames;                      // frames the object runs (flags mode 2) after Spike steps on, then back to mode 1
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 loopSE;                         // handle of loop SE 0xC0 (the SpawnEntry.unk16 slot)
} Anim;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern s16 D_800AFB04_poweredRideFlag;
extern void EventCam_Start_8004D3BC(s32);
extern void Gimmick_Trigger_8008FD10(s32, Anim *);
extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Player_SetMode_8007B3D4(s32);

s32 Gimmick_PoweredRideUpdate_80142908(Anim *self) {
    RoomObj *obj;
    SpawnEntry *e;
    s32 state;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    switch (self->state) {
    case 0:
        e = &D_800EC410_game.gimmickEntries[self->watchEntry];
        state = e->state;
        if (state == 1) {
            self->state = state;
            self->timer = 0;
            D_800AFB04_poweredRideFlag = state;
            EventCam_Start_8004D3BC(0);
            Gimmick_Trigger_8008FD10(self->target, self);
            self->loopSE = Sound_PlayLooped_800879B8(0, 0xC0);
            D_800EC410_game.freezeFlags = 7;
        }
        break;
    case 1:
        self->timer++;
        if (self->powerFrames < self->timer) {
            self->state = 3;
            self->timer = 0;
            Sound_StopSE_80088144(0xC0, self->loopSE);
        }
        break;
    case 3:
        if (D_800EC2F8_playerFloorObj == self->roomObj) {
            self->state = 4;
            self->timer = 0;
            obj->flags = (obj->flags & 0xFFF0) | 2;
            Sound_PlaySE_800878D0(0x9C);
            Player_SetMode_8007B3D4(0xB);
            D_800EC410_game.freezeFlags = 0;
        }
        break;
    case 2:
    case 4:
        self->timer++;
        if (self->timer >= self->runFrames) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
        }
        break;
    }
    return 0;
}
