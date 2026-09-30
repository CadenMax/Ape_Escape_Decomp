#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    /* 0x00 */ u8 unk00[8];
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
} Actor;

extern Game D_800EC410_game;

extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern s32 Save_ProgressByte_8009648C(s32);
extern s32 Sound_GetStartedBGMSeq_800864F0(void);
extern void Sound_StartBGM_80087534(void);

s32 Gimmick_AmbientSEInit_80143A1C(Actor *arg0) {
    SpawnEntry *p;

    if ((D_800EC410_game.room != 0x4E) ||
        (arg0->unk08 = -1,
         p = (SpawnEntry *)((u8 *)D_800EC410_game.spawnEntries + arg0->unk0E * sizeof(SpawnEntry)),
         p->state != 0)) {
        arg0->unk08 = Sound_PlayLooped_800879B8(1, 0x91);
    }
    if (Save_ProgressByte_8009648C(0xD) == 5) {
        if (Sound_GetStartedBGMSeq_800864F0() < 0) {
            Sound_StartBGM_80087534();
        }
    } else {
        arg0->unk0A = Sound_PlayLooped_800879B8(1, 0xB7);
        arg0->unk0C = Sound_PlayLooped_800879B8(1, 0xB8);
    }
    return 0;
}
