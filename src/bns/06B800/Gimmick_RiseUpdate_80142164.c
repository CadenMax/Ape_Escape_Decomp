#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_PlaySE_800878D0(s32, RoomObj *);

s32 Gimmick_RiseUpdate_80142164(SpawnEntry *arg0) {
    RoomObj *entry;
    s16 val;
    s16 div;
    s16 state;

    entry = &D_800EC410_game.roomObjs[arg0->roomObj];
    state = arg0->state;
    if (state == 4) {
        goto end;
    }
    if (state < 5) {
        goto end;
    }
    if (state != 5) {
        goto end;
    }
    if (arg0->unk6 == 0) {
        Sound_PlaySE_800878D0(0xAD, entry);
    }
    val = arg0->unk6 + 0x20;
    arg0->unk6 = val;
    if (entry->sizeY < val) {
        arg0->unk6 = entry->sizeY;
        arg0->state = 1;
        arg0->unkA = 0x2000;
        if (entry->model >= 0) {
            D_800B4E24_roomModels[entry->model].areaMask = 0;
        }
        entry->flags |= 0x8000;
    } else {
        entry->y -= 0x20;
        div = entry->sizeY / 32;
        arg0->unkA += 0x2000 / div;
        if (arg0->unkA > 0x2000) {
            arg0->unkA = 0x2000;
        }
    }
    if (entry->model >= 0) {
        D_800B4E24_roomModels[entry->model].frame = arg0->unkA;
    }
end:
    return 0;
}
