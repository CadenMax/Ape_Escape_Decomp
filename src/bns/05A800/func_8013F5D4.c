#include "ctx.h"

typedef struct Entry {
    s16 unk0;
    s16 unk2;
    s16 unk4[10];
} Entry;

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Obj;

typedef struct Globals {
    u8 pad[0x8228];
    u8 *entries;
} Globals;

extern Globals D_800EC410;

s32 func_8013F5D4(Obj *arg0) {
    u8 *e;
    Entry *p;
    s32 t1;
    s32 t2;

    if (arg0->unk2 == 0) {
        e = D_800EC410.entries;
        p = (Entry *)(e + arg0->unkA * 24);
        t1 = p->unk2;
        if (t1 == 1) {
            p = (Entry *)(e + arg0->unkC * 24);
            t2 = p->unk2;
            if (t2 == t1) {
                p = (Entry *)(e + arg0->unk8 * 24);
                p->unk2 = 5;
                arg0->unk2 = t2;
            }
        }
    }
    return 0;
}
