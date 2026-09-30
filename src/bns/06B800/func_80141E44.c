#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    char pad0[2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    char pad8[2];
    s16 unkA;
} Actor;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

s32 func_80141E44(Actor *arg0) {
    RoomObj *entry;
    s16 val;
    s16 div;
    s16 state;

    entry = &D_800EC410.roomObjs[arg0->unk4];
    state = arg0->unk2;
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
        arg0->unk2 = 1;
        arg0->unkA = 0x2000;
        if (entry->model >= 0) {
            D_800B4E24[entry->model].areaMask = 0;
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
            arg0->unk2 = 4;
            arg0->unkA = 0;
        } else {
            entry->y += 0x20;
            div = entry->sizeY / 32;
            arg0->unkA -= 0x3000 / div;
            if (arg0->unkA < 0) arg0->unkA = 0;
        }
update:
    if (entry->model >= 0) {
        D_800B4E24[entry->model].unk18 = arg0->unkA;
    }
end:
    return 0;
}
