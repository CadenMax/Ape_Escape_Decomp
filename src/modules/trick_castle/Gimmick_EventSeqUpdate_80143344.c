#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Anim {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state: 0 waiting, 1 after camera 0, 2 after camera 1, 3 done
    s16 unk4;
    s16 timer;                          // frame counter of the current step
    s16 watchEntry;                     // spawn entry whose state 1 starts event camera 0 (< 0 = gimmick off)
    s16 delay1;                         // frames after camera 0 before camera 1
    s16 delay2;                         // frames after camera 1 before camera 2
    s16 target1;                        // first spawn entry set to state 1 with camera 1
    s16 target2;                        // second spawn entry set to state 1 with camera 1
    s16 target3;                        // spawn entry set to state 5 with camera 2 and SE 0xB3
} Anim;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern void EventCam_Start_8004D3BC(s32);
extern void Sound_PlaySE_800878D0(s32);
s32 Gimmick_EventSeqUpdate_80143344(Anim *self) {
    SpawnEntry *sub;
    s32 state;

    if (self->watchEntry >= 0) {
        switch (self->state) {
        case 0:
            sub = &D_800EC410_game.gimmickEntries[self->watchEntry];
            state = sub->state;
            if (state == 1) {
                EventCam_Start_8004D3BC(0);
                D_800EC410_game.freezeFlags = 7;
                D_800EC2F8_playerFloorObj = -1;
                self->state = state;
                self->timer = 0;
            }
            return 0;
        case 1:
            self->timer++;
            if (self->timer >= self->delay1) {
                EventCam_Start_8004D3BC(1);
                D_800EC410_game.freezeFlags = 7;
                self->state = 2;
                self->timer = 0;
                sub = &D_800EC410_game.gimmickEntries[self->target1];
                sub->state = 1;
                sub = &D_800EC410_game.gimmickEntries[self->target2];
                sub->state = 1;
            }
            return 0;
        case 2:
            self->timer++;
            if (self->timer >= self->delay2) {
                EventCam_Start_8004D3BC(2);
                D_800EC410_game.freezeFlags = 7;
                self->state = 3;
                self->timer = 0;
                sub = &D_800EC410_game.gimmickEntries[self->target3];
                sub->state = 5;
                Sound_PlaySE_800878D0(0xB3);
            }
            return 0;
        }
    }
    return 0;
}
