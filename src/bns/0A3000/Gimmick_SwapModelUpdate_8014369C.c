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

s32 Gimmick_SwapModelUpdate_8014369C(Entity *arg0) {
    SpawnEntry *p;
    s32 temp;
    s16 t;
    s16 st;

    st = arg0->unk2;
    switch (st) {
    case 0:
        p = D_800EC410_game.spawnEntries + arg0->unk8;
        temp = p->state;
        if (temp == 1) {
            arg0->unk2 = temp;
            arg0->unk6 = 0x12C;
            RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[arg0->unkC], arg0->unkE);
            arg0->unk14 = Sound_PlayLooped_800879B8(0, 0xB9);
        }
        break;
    case 1:
        t = arg0->unk6 - 1;
        arg0->unk6 = t;
        if (t < 0) {
            Sound_StopSE_80088144(0xB9, arg0->unk14);
            arg0->unk2 = 2;
        } else if (t == 0x5A) {
            Sound_StartBGM_80087534();
        } else if (t < 0x5A) {
            Sound_ScaleSEVolume_80087C7C(0xB9, arg0->unk14, t, 0x5A);
        }
        break;
    case 2:
        break;
    }
    return 0;
}
