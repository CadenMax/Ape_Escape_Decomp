#include "ctx.h"

typedef struct Unk6A20 {
    s8 pad0[0x10];
    s32 unk10;
    s32 unk14;
    s8 pad18[0xE0 - 0x18];
    s32 unkE0;
} Unk6A20;

typedef struct Unk4810 {
    s8 pad0[0x14];
    u16 unk14;
    s8 pad16[2];
    u16 unk18;
    s8 pad1A[2];
    u16 unk1C;
    s8 pad1E[2];
} Unk4810;

typedef struct Vec3s {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Vec3s;

extern Unk6A20 D_800E6A20_zako[];
extern Unk4810 D_800F4810[];

extern void func_80014824(void *, s32);
extern void Model_PoseBones_800157A0(Unk6A20 *, s32);
extern void func_800300D0(Unk4810 *, s32, Vec3s *);

s32 func_80034D50(s16 arg0, u16 arg1, u16 arg2, Vec3s *arg3) {
    Unk6A20 *a;
    Unk4810 *b;

    a = &D_800E6A20_zako[arg0];
    b = &D_800F4810[arg1];
    if ((a == 0) || (((u32) a->unkE0 >> 4) & 1) == 0) {
        return 0;
    }
    func_80014824((u8 *) a + 0x60, a->unk14);
    Model_PoseBones_800157A0(a, 3);
    func_800300D0(b, a->unk10 + (arg2 << 3), arg3);
    arg3->unk0 += b->unk14;
    arg3->unk2 += b->unk18;
    arg3->unk4 += b->unk1C;
    return 1;
}
