#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctl {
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
    s16 unk14;
} Ctl;

extern Game D_800EC410_game;

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);
extern s32 Sound_StopSE_80088144(s32, s32);
extern s32 GreatWall_CountGrowApply_801404B0(RoomObj *, Ctl *);

s32 Gimmick_CountGrowUpdate_801402C0(Ctl *self) {
    RoomObj *obj;
    SpawnEntry *counter;
    s32 count;
    u16 prev;

    count = 0;
    obj = &D_800EC410_game.roomObjs[self->unk4];
    if (self->unk8 >= 0) {
        counter = &D_800EC410_game.spawnEntries[self->unk8];
        count = counter->count;
    }

    switch (self->unk2) {
    case 0:
        prev = self->unk12;
        if (count < self->unk12) {
            self->unk2 = 2;
            self->unk12 = prev - self->unkE;
        } else {
            self->unk12 = count;
            if (count >= self->unkA) {
                self->unk12 = self->unkA;
                self->unk2 = 1;
                self->unk6 = self->unkC;
            }
        }
        break;
    case 1:
        self->unk6 = self->unk6 - 1;
        if (self->unk6 < 0) {
            self->unk2 = 2;
        }
        break;
    case 2:
        self->unk12 = self->unk12 - self->unkE;
        if (self->unk12 < count) {
            self->unk12 = count;
            if (count >= self->unkA) {
                self->unk12 = self->unkA;
                self->unk2 = 1;
                self->unk6 = self->unkC;
            } else {
                self->unk2 = 0;
            }
        } else if (self->unk12 < 0) {
            self->unk12 = 0;
            self->unk2 = 0;
        }
        break;
    }

    if (self->unk12 != 0) {
        if (self->unk14 < 0) {
            self->unk14 = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, self->unk14, 0x1000, obj);
        }
    } else {
        if (self->unk14 >= 0) {
            Sound_StopSE_80088144(0x7F, self->unk14);
            self->unk14 = -1;
        }
    }
    GreatWall_CountGrowApply_801404B0(obj, self);
    return 0;
}
