#include "ctx.h"

typedef struct Struct8013C5C8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct8013C5C8;

typedef struct Struct8013C5C0 {
    void *unk0;
    void *unk4;
} Struct8013C5C0;

typedef struct Struct80138E98 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Struct80138E98;

typedef struct Struct800EC410 {
    u8 unk0[0xC];
    s32 unkC;
    u8 unk10[0x70];
    u8 entries[1][0x4078];
} Struct800EC410;

extern Struct8013C5C0 D_8013C5C0;
extern Struct8013C5C8 D_8013C5C8;
extern u8 D_800E7DC0[];
extern Struct800EC410 D_800EC410;

extern s32 func_80139950(s32);
extern void func_801397B8(void *, s32, s32);
extern void func_8013BA20(void *, void *, s32, void *);
extern void func_80137FE4(void);

void func_80138E98(Struct80138E98 *arg0, u16 *arg1) {
    s32 temp;
    void *p;
    s32 v;

    p = (void *)&arg1[2];
    temp = func_80139950(arg0->unk3);
    D_8013C5C0.unk0 = (void *)func_80137FE4;
    D_8013C5C0.unk4 = p;
    func_801397B8(p, temp, 0);
    D_8013C5C8.unk0 = 0;
    v = arg1[0];
    D_8013C5C8.unk4 = 2;
    D_8013C5C8.unk6 = 0;
    D_8013C5C8.unk2 = v << 6;
    func_8013BA20(&D_800EC410.entries[D_800EC410.unkC], D_800E7DC0, temp, &D_8013C5C8);
}
