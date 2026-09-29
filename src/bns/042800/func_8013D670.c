#include "ctx.h"

typedef struct Unk8013D670Sub {
    char pad0[0xC];
    u16 unkC;
} Unk8013D670Sub;

typedef struct Unk8013D670 {
    char pad0[0x24];
    s16 unk24;
    s16 unk26;
    u16 unk28;
    char pad2A[2];
    s16 unk2C;
    char pad2E[0x18];
    u16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x10];
    s16 unk5C;
    char pad5E[0x21];
    s8 unk7F;
    s8 unk80;
    char pad81[7];
    Unk8013D670Sub *unk88;
    char pad8C[0x28];
    s32 unkB4;
} Unk8013D670;

extern s32 func_8005830C(Unk8013D670 *, s32);
extern void Obj_PlaySE_80055424(Unk8013D670 *, s32);
extern s32 func_80058240(Unk8013D670 *, s32, s32, s32, s32, s32, s32);

void func_8013D670(Unk8013D670 *self) {
    if (func_8005830C(self, 0) == 6) {
        self->unk80 = 4;
        self->unk7F = 3;
        self->unk5C = self->unk88->unkC;
        Obj_PlaySE_80055424(self, 0x51);
        return;
    }
    self->unkB4 = func_80058240(self, 0x96, self->unk24,
                                (s16)(self->unk28 - ((s16)self->unk46 >> 1)),
                                self->unk2C, self->unk48, self->unk4A);
}
