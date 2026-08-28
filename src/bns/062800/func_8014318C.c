#include "ctx.h"

typedef struct Entry {
    s32 unk0;
    u8 pad4[0x24];
} Entry;

typedef struct Obj {
    u8 pad0[0x16];
    s16 unk16;
    u8 pad18[0x8];
} Obj;

typedef struct Actor {
    u8 pad0[0xC];
    s16 unkC;
} Actor;

typedef struct Globals {
    u8 pad0[0x8132];
    u16 unk8132;
    u8 pad8134[0x10C];
    Entry *unk8240;
    u8 pad8244[0x50];
    s32 unk8294;
} Globals;

extern Globals D_800EC410;
extern s16 D_800AFB00;
extern Obj *D_800B4E24;

s32 func_8014318C(Actor *arg0) {
    Entry *p;
    s32 i;

    if (D_800EC410.unk8132 == 0) {
        D_800AFB00 = 0;
    } else if (D_800AFB00 != 0) {
        i = arg0->unkC;
        if (i >= 0) {
            D_800B4E24[i].unk16 = 0;
        }
        p = D_800EC410.unk8240;
        if (p == 0) {
            return 0;
        }
        for (i = 0; i < D_800EC410.unk8294; i++) {
            if (p->unk0 == 3) {
                p->unk0 = 0;
            }
            p++;
        }
    }
    return 0;
}
