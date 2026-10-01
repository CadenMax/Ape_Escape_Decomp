#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct SoundObj {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} SoundObj;

extern Game D_800EC410_game;

extern s16 Sound_PlayLooped_800879B8(s32 a, s32 b);
extern void Sound_SetSEPosVolume_80087C0C(s32 a, s32 b, s32 c, RoomObj *d);
extern void Sound_StopSE_80088144(s32 a, s32 b);
extern void TrickCastle_CountGrowApply_80143E94(RoomObj *a, SoundObj *b);

s32 Gimmick_CountGrowUpdate_80143CC0(SoundObj *self, s32 count) {
    s32 cur;
    RoomObj *obj;
    SpawnEntry *ent;

    cur = count;
    obj = &D_800EC410_game.roomObjs[self->unk4];
    if (self->unkA >= 0) {
        ent = &D_800EC410_game.spawnEntries[self->unkA];
        cur = ent->count;
    }

    switch (self->state) {
    case 0:
        if (cur < self->unk6) {
            self->state = 2;
        } else {
            self->unk6 = cur;
            if (cur >= 0x1000) {
                self->unk6 = 0x1000;
                self->state = 1;
                self->unk12 = self->unkC;
            }
        }
        break;
    case 1:
        if (--self->unk12 < 0) {
            self->state = 2;
        }
        break;
    case 2:
        self->unk6 -= self->unkE;
        if (self->unk6 < cur) {
            self->unk6 = cur;
            self->state = 0;
        } else if (self->unk6 < self->unk10) {
            self->unk6 = self->unk10;
            self->state = 0;
        }
        break;
    }

    if (self->unk6 != self->unk10) {
        if (self->unk14 < 0) {
            self->unk14 = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, self->unk14, 0x1800, obj);
        }
    } else if (self->unk14 >= 0) {
        Sound_StopSE_80088144(0x7F, self->unk14);
        self->unk14 = -1;
    }
    TrickCastle_CountGrowApply_80143E94(obj, self);
    return 0;
}
