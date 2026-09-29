#include "ctx.h"

typedef struct Unk80B4DC8 {
    /* 0x00 */ u8 unk00[0x24];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ u8 unk26[0x6];
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ u8 unk2E[0x32];
    /* 0x60 */ s16 unk60;
    /* 0x62 */ s16 unk62;
    /* 0x64 */ s16 unk64;
} Unk80B4DC8;

extern Unk80B4DC8 *D_800B4DC8_curMonkey;
extern Unk80B4DC8 *D_800B4DB8;

extern s32 func_80033AEC(void);
extern s32 func_80033A5C(void);
extern void func_80030200(s16 *, s16 *);
extern void Monkey_SelectNode_8003B094(s32, s32);
extern void func_80037570(void);

void func_80040190(void) {
    Unk80B4DC8 *self;
    Unk80B4DC8 *other;

    if (func_80033AEC() != 0) {
        self = D_800B4DC8_curMonkey;
        other = D_800B4DB8;
        self->unk60 = other->unk24 - self->unk24;
        self->unk62 = 0;
        self->unk64 = other->unk2C - self->unk2C;
        func_80030200(&self->unk60, &self->unk60);
    }
    if (func_80033A5C() == 0) {
        Monkey_SelectNode_8003B094(0, 0);
        func_80037570();
    }
}
