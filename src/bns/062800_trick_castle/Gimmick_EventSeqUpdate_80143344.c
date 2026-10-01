#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Anim {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Anim;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern void EventCam_Start_8004D3BC(s32);
extern void Sound_PlaySE_800878D0(s32);
s32 Gimmick_EventSeqUpdate_80143344(Anim *self) {
    SpawnEntry *sub;
    s32 state;

    if (self->unk8 >= 0) {
        switch (self->unk2) {
        case 0:
            sub = &D_800EC410_game.spawnEntries[self->unk8];
            state = sub->state;
            if (state == 1) {
                EventCam_Start_8004D3BC(0);
                D_800EC410_game.freezeFlags = 7;
                D_800EC2F8_playerFloorObj = -1;
                self->unk2 = state;
                self->unk6 = 0;
            }
            return 0;
        case 1:
            self->unk6++;
            if (self->unk6 >= self->unkA) {
                EventCam_Start_8004D3BC(1);
                D_800EC410_game.freezeFlags = 7;
                self->unk2 = 2;
                self->unk6 = 0;
                sub = &D_800EC410_game.spawnEntries[self->unkE];
                sub->state = 1;
                sub = &D_800EC410_game.spawnEntries[self->unk10];
                sub->state = 1;
            }
            return 0;
        case 2:
            self->unk6++;
            if (self->unk6 >= self->unkC) {
                EventCam_Start_8004D3BC(2);
                D_800EC410_game.freezeFlags = 7;
                self->unk2 = 3;
                self->unk6 = 0;
                sub = &D_800EC410_game.spawnEntries[self->unk12];
                sub->state = 5;
                Sound_PlaySE_800878D0(0xB3);
            }
            return 0;
        }
    }
    return 0;
}
