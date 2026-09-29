#include "ctx.h"

typedef struct EntityB {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ u16 unk08;
    /* 0x0A */ u8 pad0A[0x24 - 0x0A];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ u16 unk26;
} EntityB;

typedef struct AnimEntry {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
} AnimEntry;

typedef struct EntityA {
    /* 0x00 */ u8 pad00[0x24];
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u16 unk2A;
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ u16 unk2E;
    /* 0x30 */ u8 pad30[0x50 - 0x30];
    /* 0x50 */ u32 unk50;
    /* 0x54 */ u8 pad54[0x5C - 0x54];
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ u16 unk5E;
    /* 0x60 */ u8 pad60[0x7F - 0x60];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 pad80[0x88 - 0x80];
    /* 0x88 */ AnimEntry *unk88;
    /* 0x8C */ u8 pad8C[0xCD - 0x8C];
    /* 0xCD */ u8 unkCD;
    /* 0xCE */ u8 unkCE;
} EntityA;

extern EntityB *func_800721D0(int);
extern void func_80052600(EntityA *);
extern void func_80052884(EntityA *);
extern void Obj_PlaySE_80055424(EntityA *, int);
extern void func_8005746C(EntityA *, s16, s16, s16);

void func_80140DAC(EntityA *arg0) {
    EntityB *temp;

    if ((arg0->unk50 >> 28) == 0xB) {
        temp = func_800721D0(((u16) arg0->unk50) & 0xFFF);
        if ((temp->unk24 & 0xFF00) == 0x800) {
            arg0->unkCE = arg0->unk7F;
            arg0->unk7F = arg0->unkCD;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk00;
            func_80052600(arg0);
            func_80052884(arg0);
            return;
        }
        Obj_PlaySE_80055424(arg0, 0x67);
        func_8005746C(arg0, (s16) (temp->unk00 - arg0->unk24), (s16) (arg0->unk28 - temp->unk04), (s16) (temp->unk08 - arg0->unk2C));
    }
}
