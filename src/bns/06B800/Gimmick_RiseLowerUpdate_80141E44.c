#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

// Probably the target of Type 0x71's Gimmick_Signal(13, 0, 0) and Type 0x2C's Gimmick_Signal(12, 2, 0). Both move state 4 to 5, and this handler and Gimmick_RiseUpdate start at state 4. Which entry index maps to which handler was not checked.
s32 Gimmick_RiseLowerUpdate_80141E44(SpawnEntry *arg0) {
    RoomObj *entry;
    s16 val;
    s16 div;
    s16 state;

    entry = &D_800EC410_game.roomObjs[arg0->roomObj];
    state = arg0->state;
    if (state == 2) goto down;
    if (state < 3) goto end;
    if (state == 4) goto end;
    if (state != 5) goto end;
    if (arg0->unk6 == 0) {
        Sound_PlaySEAt_80087AF8(0xAD, entry);
    }
    val = arg0->unk6 + 0x20;
    arg0->unk6 = val;
    if (entry->sizeY < val) {
        arg0->unk6 = entry->sizeY;
        arg0->state = 1;
        arg0->unkA = 0x2000;
        if (entry->model >= 0) {
            D_800B4E24_roomModels[entry->model].areaMask = 0;
        } else {
            goto end;
        }

    } else {
        entry->y -= 0x20;
        div = entry->sizeY / 32;
        arg0->unkA += 0x2000 / div;
        if (arg0->unkA > 0x2000) {
            arg0->unkA = 0x2000;
        }
    }
        goto update;
down:
        if (arg0->unk6 == entry->sizeY) {
            Sound_PlaySEAt_80087AF8(0xAD, entry);
        }
        arg0->unk6 -= 0x20;
        if (arg0->unk6 < 0) {
            arg0->unk6 = 0;
            arg0->state = 4;
            arg0->unkA = 0;
        } else {
            entry->y += 0x20;
            div = entry->sizeY / 32;
            arg0->unkA -= 0x3000 / div;
            if (arg0->unkA < 0) arg0->unkA = 0;
        }
update:
    if (entry->model >= 0) {
        D_800B4E24_roomModels[entry->model].frame = arg0->unkA;
    }
end:
    return 0;
}
