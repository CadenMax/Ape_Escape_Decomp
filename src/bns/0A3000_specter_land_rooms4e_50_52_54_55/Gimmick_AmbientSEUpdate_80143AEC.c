#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj {
    s32 unk0;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Obj;

extern Game D_800EC410_game;

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, s16 *);
extern s32 Save_ProgressByte_8009648C(s32);
extern void Snd_SetSEVolScale_800A3650(s32, s32, s32);

s32 Gimmick_AmbientSEUpdate_80143AEC(Obj *self) {
    s16 pos[3];
    SpawnEntry *p;

    if (D_800EC410_game.room == 0x4E) {
        p = (SpawnEntry *)((s32)D_800EC410_game.spawnEntries + self->unkE * sizeof(SpawnEntry));
        if (p->state != 0) {
            if (self->unk8 < 0) {
                self->unk8 = Sound_PlayLooped_800879B8(1, 0x91);
            } else {
                pos[1] = -0x140;
                pos[0] = 0;
                pos[2] = 0xE00;
                Sound_SetSEPosVolume_80087C0C(0x91, self->unk8, 0x1800, pos);
            }
        }
    } else {
        pos[1] = -0x2048;
        pos[0] = 0;
        pos[2] = -0x2600;
        Sound_SetSEPosVolume_80087C0C(0x91, self->unk8, 0x1800, pos);
    }
    if (Save_ProgressByte_8009648C(0xD) != 5) {
        Snd_SetSEVolScale_800A3650(self->unkA, 0x1000, 0x1000);
        Snd_SetSEVolScale_800A3650(self->unkC, 0x1000, 0x1000);
    }
    return 0;
}
