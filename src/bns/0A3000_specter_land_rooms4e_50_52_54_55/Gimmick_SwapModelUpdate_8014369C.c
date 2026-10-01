#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Entity {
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
} Entity;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void RoomModel_BindFromTable_80015CE8(RoomModel *, s32);
extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_StartBGM_80087534(void);
extern void Sound_ScaleSEVolume_80087C7C(s32, s32, s32, s32);

s32 Gimmick_SwapModelUpdate_8014369C(Entity *self) {
    SpawnEntry *e;
    s32 trig;
    s16 timer;
    s16 state;

    state = self->unk2;
    switch (state) {
    case 0:
        e = D_800EC410_game.spawnEntries + self->unk8;
        trig = e->state;
        if (trig == 1) {
            self->unk2 = trig;
            self->unk6 = 0x12C;
            RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[self->unkC], self->unkE);
            self->unk14 = Sound_PlayLooped_800879B8(0, 0xB9);
        }
        break;
    case 1:
        timer = self->unk6 - 1;
        self->unk6 = timer;
        if (timer < 0) {
            Sound_StopSE_80088144(0xB9, self->unk14);
            self->unk2 = 2;
        } else if (timer == 0x5A) {
            Sound_StartBGM_80087534();
        } else if (timer < 0x5A) {
            Sound_ScaleSEVolume_80087C7C(0xB9, self->unk14, timer, 0x5A);
        }
        break;
    case 2:
        break;
    }
    return 0;
}
