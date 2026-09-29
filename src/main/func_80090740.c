#include "ctx.h"

typedef struct {
    char unk0[2];
    s16 unk2;
    s16 unk4;
    char unk6[6];
    s16 unkC;
    s16 unkE;
    s16 unk10;
} UnkA80090740;

typedef struct {
    char unk0[0xE];
    s16 unkE;
    char unk10[0x28];
} UnkB80090740;

typedef struct {
    char unk0[0x8214];
    UnkB80090740 *unk8214;
} UnkEC41080090740;

extern UnkEC41080090740 D_800EC410;

extern void Sound_PlaySEAt_80087AF8(s32, UnkB80090740 *);
extern void func_8008FD10(s16, UnkA80090740 *);
extern void func_80090F34(s16, s16, s16, s32);
extern s32 func_80090834(s32, UnkB80090740 *);

s32 func_80090740(UnkA80090740 *arg0) {
    UnkB80090740 *sp;

    sp = &D_800EC410.unk8214[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        if (func_80090834(1, sp) != 0) {
            func_8008FD10(arg0->unkC, arg0);
            arg0->unk2 = 1;
            Sound_PlaySEAt_80087AF8(0x75, sp);
            func_80090F34(sp->unkE, arg0->unk10, arg0->unkE, arg0->unk10);
        }
        break;
    case 1:
        if (func_80090834(1, sp) == 0) {
            func_8008FD10(arg0->unkC, arg0);
            arg0->unk2 = 0;
            func_80090F34(sp->unkE, arg0->unkE, arg0->unkE, arg0->unk10);
        }
        break;
    }
    return 0;
}
