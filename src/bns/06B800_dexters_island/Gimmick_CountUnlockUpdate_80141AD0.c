#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Arg;

extern Game D_800EC410_game;
extern void EventCam_Start_8004D3BC(s32);
extern void Sound_PlaySE_800878D0(s32);

s32 Gimmick_CountUnlockUpdate_80141AD0(Arg *self) {
    s16 idx;
    SpawnEntry *sp;

    idx = self->unk8;
    if (idx < 0) {
        return 0;
    }
    switch (self->unk2) {
    case 0:
        sp = (SpawnEntry *)((u8 *)D_800EC410_game.spawnEntries + idx * sizeof(SpawnEntry));
        if ((sp->count >= self->unkA) && (D_800EC410_game.playerMode == 8)) {
            self->unk2 = 1;
        }
        break;
    case 1:
        if (D_800EC410_game.playerMode == 0) {
            sp = (SpawnEntry *)((u8 *)D_800EC410_game.spawnEntries + self->unkE * sizeof(SpawnEntry));
            sp->state = 5;
            EventCam_Start_8004D3BC(self->unkC - 1);
            D_800EC410_game.freezeFlags = 7;
            self->unk2 = 2;
            Sound_PlaySE_800878D0(0x80);
        }
        break;
    case 2:
        break;
    }
    return 0;
}
