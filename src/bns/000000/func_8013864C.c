#include "ctx.h"

typedef struct UnkArg8013864C {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} UnkArg8013864C;

typedef struct Unk8013C5C0 {
    void (*unk0)(UnkArg8013864C *, void *);
    void *unk4;
} Unk8013C5C0;

typedef struct Unk800EC410 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 pad10[0x70];
    u8 entries[1][0x4078];
} Unk800EC410;

extern Unk8013C5C0 D_8013C5C0;
extern s16 D_8013C5C8[4];
extern Unk800EC410 D_800EC410;
extern u8 D_800E7DC0[];

extern s32 func_80139950(s32);
extern void func_80139888(void *, s32);
extern void func_8013BA20(void *, void *, s32, s16 *);

void func_8013864C(UnkArg8013864C *arg0, void *arg1) {
    s32 temp;

    temp = func_80139950(arg0->unk3);
    D_8013C5C0.unk0 = func_8013864C;
    D_8013C5C0.unk4 = arg1;
    func_80139888(arg1, temp);
    D_8013C5C8[0] = 0;
    D_8013C5C8[1] = 0;
    D_8013C5C8[2] = 2;
    D_8013C5C8[3] = 0;
    func_8013BA20(&D_800EC410.entries[D_800EC410.unkC], D_800E7DC0, temp, D_8013C5C8);
}
