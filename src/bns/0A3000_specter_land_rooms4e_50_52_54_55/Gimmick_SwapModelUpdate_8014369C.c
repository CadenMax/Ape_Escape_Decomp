#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Entity {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 unk4;
    s16 timer;                          // countdown from 300 after the swap: the BGM starts at 90 and SE 0xB9 fades below it
    s16 watchEntry;                     // spawn entry whose state 1 swaps the model
    s16 unkA;
    s16 model;                          // index into D_800B4E24_roomModels
    s16 mesh;                           // mesh bound to the model (RoomModel_BindFromTable_80015CE8 second argument, an index into Game.modelTable)
    s16 unk10;
    s16 unk12;
    s16 loopSE;                         // handle of loop SE 0xB9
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

    state = self->state;
    switch (state) {
    case 0:
        e = D_800EC410_game.gimmickEntries + self->watchEntry;
        trig = e->state;
        if (trig == 1) {
            self->state = trig;
            self->timer = 0x12C;
            RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[self->model], self->mesh);
            self->loopSE = Sound_PlayLooped_800879B8(0, 0xB9);
        }
        break;
    case 1:
        timer = self->timer - 1;
        self->timer = timer;
        if (timer < 0) {
            Sound_StopSE_80088144(0xB9, self->loopSE);
            self->state = 2;
        } else if (timer == 0x5A) {
            Sound_StartBGM_80087534();
        } else if (timer < 0x5A) {
            Sound_ScaleSEVolume_80087C7C(0xB9, self->loopSE, timer, 0x5A);
        }
        break;
    case 2:
        break;
    }
    return 0;
}
