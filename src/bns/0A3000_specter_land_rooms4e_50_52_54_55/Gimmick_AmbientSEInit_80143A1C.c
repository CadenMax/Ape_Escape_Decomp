#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    u8 unk00[8]; // 0x00
    s16 loopSE91;                       // handle of loop SE 0x91, -1 = none
    s16 loopSEB7;                       // handle of loop SE 0xB7
    s16 loopSEB8;                       // handle of loop SE 0xB8
    s16 watchEntry;                     // spawn entry whose state gates SE 0x91 in room 0x4E
} Actor;

extern Game D_800EC410_game;

extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern s32 Save_ProgressByte_8009648C(s32);
extern s32 Sound_GetStartedBGMSeq_800864F0(void);
extern void Sound_StartBGM_80087534(void);

s32 Gimmick_AmbientSEInit_80143A1C(Actor *self) {
    SpawnEntry *p;

    if ((D_800EC410_game.room != 0x4E) ||
        (self->loopSE91 = -1,
         p = (SpawnEntry *)((u8 *)D_800EC410_game.gimmickEntries + self->watchEntry * sizeof(SpawnEntry)),
         p->state != 0)) {
        self->loopSE91 = Sound_PlayLooped_800879B8(1, 0x91);
    }
    if (Save_ProgressByte_8009648C(0xD) == 5) {
        if (Sound_GetStartedBGMSeq_800864F0() < 0) {
            Sound_StartBGM_80087534();
        }
    } else {
        self->loopSEB7 = Sound_PlayLooped_800879B8(1, 0xB7);
        self->loopSEB8 = Sound_PlayLooped_800879B8(1, 0xB8);
    }
    return 0;
}
