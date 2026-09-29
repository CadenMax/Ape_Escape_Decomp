#include "ctx.h"

typedef struct Entry {
    u8 pad0[6];
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[2];
    s16 unkE;
    u8 pad10[0xE];
    s16 unk1E;
    u8 pad20[0x18];
} Entry;

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Arg0;

typedef struct Unk800EC410 {
    u8 pad0[0x8214];
    Entry *unk8214;
} Unk800EC410;

extern Unk800EC410 D_800EC410;

extern void func_8008FD10(s16, Arg0 *);
extern void Sound_PlaySEAt_80087AF8(s32, Entry *);
extern void func_80140404(s16, s16, s16, s16);
extern void func_80140454(Arg0 *, Entry *, s32);

s32 func_80140350(Arg0 *arg0) {
    Entry *temp_s0;
    s16 temp;

    temp_s0 = &D_800EC410.unk8214[arg0->unk4];
    if ((arg0->unk2 == 0) && (temp_s0->unk1E >= 0)) {
        func_8008FD10(arg0->unkC, arg0);
        arg0->unk2 = 1;
        func_80140454(arg0, temp_s0, 0x100);
        Sound_PlaySEAt_80087AF8(0x75, temp_s0);
        temp = arg0->unk10;
        func_80140404(temp_s0->unkE, temp, arg0->unkE, temp);
    }
    return 0;
}
