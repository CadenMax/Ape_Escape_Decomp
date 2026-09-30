#include "ctx.h"
#include "monkey.h"

typedef struct Unk80B4DB8 {
    /* 0x00 */ u8 unk00[0x24];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ u8 unk26[0x6];
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ u8 unk2E[0x32];
    /* 0x60 */ s16 unk60;
    /* 0x62 */ s16 unk62;
    /* 0x64 */ s16 unk64;
} Unk80B4DB8;

extern Monkey *D_800B4DC8_curMonkey;
extern Unk80B4DB8 *D_800B4DB8_monkeyTarget;

extern s32 Monkey_AnimJustStarted_80033AEC(void);
extern s32 Monkey_ActionRunning_80033A5C(void);
extern void func_80030200(s16 *, s16 *);
extern void Monkey_SelectNode_8003B094(s32, s32);
extern void Monkey_DecideAlert_80037570(void);

void MonkeyAct_Notice_80040190(void) {
    Monkey *self;
    Unk80B4DB8 *other;

    if (Monkey_AnimJustStarted_80033AEC() != 0) {
        self = D_800B4DC8_curMonkey;
        other = D_800B4DB8_monkeyTarget;
        self->dir.vx = other->unk24 - self->posX;
        self->dir.vy = 0;
        self->dir.vz = other->unk2C - self->posZ;
        func_80030200((s16 *)&self->dir, (s16 *)&self->dir);
    }
    if (Monkey_ActionRunning_80033A5C() == 0) {
        Monkey_SelectNode_8003B094(0, 0);
        Monkey_DecideAlert_80037570();
    }
}
