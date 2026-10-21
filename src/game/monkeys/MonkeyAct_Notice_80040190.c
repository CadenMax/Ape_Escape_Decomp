#include "ctx.h"
#include "monkey.h"

typedef struct Unk80B4DB8 {
    u8 unk00[0x24]; // 0x00
    s16 posX;                           // 0x24 target posX (low 16 bits of Player/RCCar posX)
    u8 unk26[0x6]; // 0x26
    s16 posZ;                           // 0x2C target posZ (low 16 bits of Player/RCCar posZ)
    u8 unk2E[0x32]; // 0x2E
    s16 unk60; // 0x60
    s16 unk62; // 0x62
    s16 unk64; // 0x64
} Unk80B4DB8;

extern Monkey *D_800B4DC8_curMonkey;
extern Unk80B4DB8 *D_800B4DB8_monkeyTarget;

extern s32 Monkey_AnimJustStarted_80033AEC(void);
extern s32 Monkey_ActionRunning_80033A5C(void);
extern void VectorNormalSS(s16 *, s16 *);
extern void Monkey_SelectNode_8003B094(s32, s32);
extern void Monkey_DecideAlert_80037570(void);

void MonkeyAct_Notice_80040190(void) {
    Monkey *self;
    Unk80B4DB8 *other;

    if (Monkey_AnimJustStarted_80033AEC() != 0) {
        self = D_800B4DC8_curMonkey;
        other = D_800B4DB8_monkeyTarget;
        self->dir.vx = other->posX - self->posX;
        self->dir.vy = 0;
        self->dir.vz = other->posZ - self->posZ;
        VectorNormalSS((s16 *)&self->dir, (s16 *)&self->dir);
    }

    if (Monkey_ActionRunning_80033A5C() == 0) {
        Monkey_SelectNode_8003B094(0, 0);
        Monkey_DecideAlert_80037570();
    }
}
