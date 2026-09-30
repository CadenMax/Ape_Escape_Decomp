#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern s32 Gimmick_Trigger_8008FD10(s32, SpawnEntry *);

s32 Gimmick_SinkBlockInit_8013DE90(SpawnEntry *arg0) {
    RoomObj *sp;
    s32 idx;
    s32 idx2;

    sp = &D_800EC410_game.roomObjs[arg0->roomObj];
    sp->flags = (sp->flags & 0xFFF0) | 1;
    if (arg0->unk8 == 0) {
        arg0->state = 0;
        arg0->unk6 = 0;
        sp->colFlags = 1;
        sp->kind = (sp->kind & 0xF0FF) | 0x500;
    } else {
        arg0->state = 2;
        Gimmick_Trigger_8008FD10(arg0->unkC, arg0);
        idx = sp->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }
        sp->kind = sp->kind & 0xF0FF;
        idx2 = sp->model;
        sp->y = sp->y + arg0->unk10;
        if (idx2 >= 0) {
            D_800B4E24_roomModels[idx2].posY = D_800B4E24_roomModels[idx2].posY + arg0->unk10;
        }
        arg0->unk6 = 0;
    }
    return 0;
}
