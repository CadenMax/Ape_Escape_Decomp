#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern s16 Sound_PlayLooped_800879B8(s32, s32);

s32 Gimmick_ZapBarrierInit_8013D308(SpawnEntry *self) {
    SpawnEntry *ent;

    ent = &D_800EC410_game.gimmickEntries[self->unk8];
    self->unk6 = 0;
    if (ent->state >= 2) {
        self->state = 1;
    } else {
        self->state = 0;
        self->unk16 = Sound_PlayLooped_800879B8(1, 0x66);
    }
    return 0;
}
