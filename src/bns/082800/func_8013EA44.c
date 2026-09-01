#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Arg8013EA44;

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    u8 pad10[0x8];
    u16 unk18;
    u8 pad1A[0x18];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} EntA;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x14];
} EntB;

typedef struct {
    u8 pad0[0x16];
    u16 unk16;
    u8 pad18[0x4];
    void *unk1C;
} EntC;

typedef struct {
    u8 pad0[0x8214];
    EntA *unk8214;
    u8 pad8218[0x10];
    EntB *unk8228;
} BigThing;

extern BigThing D_800EC410;
extern EntC *D_800B4E24;

extern void func_8013ED24(EntA *);
extern void func_800147F0(SVECTOR *, void *);

s32 func_8013EA44(Arg8013EA44 *arg0) {
    SVECTOR scale;
    EntA *ent;
    EntB *ent2;
    s32 idx;
    s32 temp;

    ent = &D_800EC410.unk8214[arg0->unk4];
    idx = ent->unkE;
    ent->unk18 = (ent->unk18 & 0xFFF0) | 1;
    if (idx >= 0) {
        D_800B4E24[idx].unk16 = 0;
    }
    temp = arg0->unkA;
    arg0->unk6 = 0;
    if (temp < 0) {
        goto fail;
    }
    ent2 = &D_800EC410.unk8228[temp];
    if (ent2->unk2 != 1) {
        goto fail;
    }
    idx = ent->unkE;
    if (idx >= 0) {
        D_800B4E24[idx].unk16 = 0xFFFF;
    }
    arg0->unk2 = 3;
loop:
    if (ent->unk32 < arg0->unkC) {
        func_8013ED24(ent);
        goto loop;
    }
    if (ent->unkE >= 0) {
        scale.vx = 0x1000;
        scale.vy = 0x1000;
        scale.vz = 0x1000;
        func_800147F0(&scale, D_800B4E24[ent->unkE].unk1C);
    }
    return 0;
fail:
    arg0->unk2 = 0;
    return 0;
}
