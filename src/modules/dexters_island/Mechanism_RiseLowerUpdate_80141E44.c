#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

// Mechanism_Signal cmds 12 and 13 move an entry from state 4 to 5; Type 0x71 sends (13, 0, 0) and Type 0x2C (12, 2, 0). Neither reaches this handler: in room 0x1C entry 2 is Mechanism_Rise, in 0x1B the signal leaves entry 0 alone, and room 0x1A (RiseLower) has no sender (seen in PCSX-Redux, in-game tests round 14).
s32 Mechanism_RiseLowerUpdate_80141E44(Mechanism *e) {
    RoomObj *obj;
    s16 val;
    s16 div;
    s16 state;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    state = e->state;
    // goto dispatch (2 first, then <3 / 4 / 5): a switch builds a different compare
    // tree and the two bodies share the update tail -- needed for the byte match
    if (state == 2) goto down;

    if (state < 3) goto end;

    if (state == 4) goto end;

    if (state != 5) goto end;

    if (e->unk6 == 0) {
        Sound_PlaySEAt_80087AF8(0xAD, obj);
    }

    val = e->unk6 + 0x20;
    e->unk6 = val;

    if (obj->sizeY < val) {
        e->unk6 = obj->sizeY;
        e->state = 1;
        e->unkA = 0x2000;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].areaMask = 0;
        } else {
            goto end;
        }

    } else {
        obj->y -= 0x20;
        div = obj->sizeY / 32;
        e->unkA += 0x2000 / div;
        if (e->unkA > 0x2000) {
            e->unkA = 0x2000;
        }
    }

        goto update;
down:
        if (e->unk6 == obj->sizeY) {
            Sound_PlaySEAt_80087AF8(0xAD, obj);
        }

        e->unk6 -= 0x20;
        if (e->unk6 < 0) {
            e->unk6 = 0;
            e->state = 4;
            e->unkA = 0;
        } else {
            obj->y += 0x20;
            div = obj->sizeY / 32;
            e->unkA -= 0x3000 / div;
            if (e->unkA < 0) e->unkA = 0;
        }
update:
    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].frame = e->unkA;
    }
end:
    return 0;
}
