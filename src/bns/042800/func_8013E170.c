#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Actor;

typedef struct RoomObj {
    s8 pad0[0xE];
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u16 unk18;
    s8 pad1A[0x38 - 0x1A];
} Entity;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_8013E170(Actor *arg0) {
    Entity *ent;
    s16 idx;

    ent = &D_800EC410.roomObjs[arg0->unk4];
    if ((arg0->unk8 >> 8) == 0) {
        arg0->unk2 = 0;
        arg0->unk6 = 3;
        arg0->unkA = 0;
        arg0->unk16 = 0;
    } else {
        arg0->unk2 = 2;
        idx = ent->unkE;
        if (idx >= 0) {
            D_800B4E24[idx].areaMask = 0;
        }
        ent->unk18 |= 0x8000;
    }
    return 0;
}
