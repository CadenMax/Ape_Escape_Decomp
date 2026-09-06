#include "ctx.h"

typedef struct Entry {
    u8 pad0[0x18];
    u16 unk18;
    u8 pad1A[0x1E];
} Entry;

typedef struct Globals {
    u8 pad0[0x8214];
    Entry *entries;
} Globals;

extern Globals D_800EC410;

typedef struct Arg {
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
    s16 unk16;
} Arg;

extern void func_80091CE4(s16, s16, s16);

s32 func_80140C78(Arg *arg0) {
    s16 t;
    Entry *e;

    if (arg0->unkA == 0) {
        arg0->unk2 = 0;
        t = arg0->unkC;
        if (t >= 0) {
            e = (Entry *)((u8 *)D_800EC410.entries + t * 0x38);
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
        }
        t = arg0->unkE;
        if (t >= 0) {
            e = (Entry *)((u8 *)D_800EC410.entries + t * 0x38);
            e->unk18 |= 0x8000;
        }
        t = arg0->unk10;
        if (t >= 0) {
            e = (Entry *)((u8 *)D_800EC410.entries + t * 0x38);
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
        }
        t = arg0->unk12;
        if (t >= 0) {
            e = (Entry *)((u8 *)D_800EC410.entries + t * 0x38);
            e->unk18 |= 0x8000;
        }
        arg0->unk6 = 0;
    } else {
        arg0->unk2 = 2;
        t = arg0->unkC;
        if (t >= 0) {
            e = (Entry *)((u8 *)D_800EC410.entries + t * 0x38);
            e->unk18 |= 0x8000;
        }
        t = arg0->unkE;
        if (t >= 0) {
            e = (Entry *)((u8 *)D_800EC410.entries + t * 0x38);
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
        }
        t = arg0->unk10;
        if (t >= 0) {
            e = (Entry *)((u8 *)D_800EC410.entries + t * 0x38);
            e->unk18 |= 0x8000;
        }
        t = arg0->unk12;
        if (t >= 0) {
            e = (Entry *)((u8 *)D_800EC410.entries + t * 0x38);
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
        }
        arg0->unk6 = 0x400;
        func_80091CE4(arg0->unk8, arg0->unk14, 0x400);
        func_80091CE4(arg0->unk8, arg0->unk16, arg0->unk6);
    }
    return 0;
}
