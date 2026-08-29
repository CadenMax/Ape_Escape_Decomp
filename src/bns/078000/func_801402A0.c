#include "ctx.h"

typedef struct Entry {
    /* 0x00 */ u8 pad0[0xE];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u8 pad10[0x28];
} Entry;

typedef struct Arg0 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
} Arg0;

typedef struct UnkGlobal {
    u8 pad0[0x8214];
    Entry *unk8214;
} UnkGlobal;

extern UnkGlobal D_800EC410;

extern void func_8008FD10(s32, Arg0 *);
extern void func_80140404(s32, s32, s32, s32);
extern void func_80140454(Arg0 *, Entry *, s32);

s32 func_801402A0(Arg0 *arg0) {
    Entry *e;
    s32 var_s1;

    e = D_800EC410.unk8214 + arg0->unk4;
    if (arg0->unkA == 0) {
        var_s1 = arg0->unkE;
        arg0->unk2 = 0;
    } else {
        var_s1 = arg0->unk10;
        func_8008FD10(arg0->unkC, arg0);
        arg0->unk2 = 1;
    }
    func_80140404(e->unkE, var_s1, arg0->unkE, arg0->unk10);
    func_80140454(arg0, e, 0x80);
    return 0;
}
