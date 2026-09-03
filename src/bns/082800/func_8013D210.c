#include "ctx.h"

typedef struct Sprite {
    u8 pad0[0x12];
    u16 unk12;
    u8 pad14[0x2];
    s16 unk16;
    u8 pad18[0x8];
} Sprite;

typedef struct AnimEntry {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x14];
} AnimEntry;

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    u16 unkE;
    s16 unk10;
} Actor;

extern Sprite *D_800B4E24;
extern AnimEntry *D_800EC410[];

s32 func_8013D210(Actor *actor) {
    AnimEntry *entry;
    s16 state;
    s32 next;
    s32 unused[2];

    entry = &D_800EC410[0x208A][actor->unk8];
    state = actor->unk2;
    if (state != 1) {
        if (state < 2) {
            if (state == 0) {
                next = entry->unk2;
                if (next == 1) {
                    actor->unk2 = next;
                    actor->unk6 = 0;
                    actor->unkA = D_800B4E24[actor->unkC].unk12;
                }
            }
        }
    } else {
        actor->unk6 = actor->unk6 + actor->unkE;
        if (actor->unk10 < (s16)actor->unk6) {
            actor->unk2 = 2;
            if (actor->unkC >= 0) {
                D_800B4E24[actor->unkC].unk16 = 0;
            }
        }
        D_800B4E24[actor->unkC].unk12 = actor->unkA + actor->unk6;
    }
    return 0;
}
