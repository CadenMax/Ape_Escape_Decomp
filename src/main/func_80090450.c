#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Arg;

typedef struct {
    char pad0[0xE];
    s16 unkE;
    char pad10[8];
    u16 unk18;
    char pad1A[0x1E];
} UnkA80090740;

typedef struct {
    char pad0[0x8214];
    UnkA80090740 *unk8214;
} StructEC410;

extern StructEC410 D_800EC410;
extern u8 *D_800B4E24;

extern void func_8008FD10(s16, Arg *);
extern void func_80090F34(s16, s16, s16, s32);
extern void func_80015CE8(void *arg0, s32 arg1);

s32 func_80090450(Arg *arg0) {
    s32 temp_s0;
    s16 temp_v1;
    s32 var_s2;
    u16 temp_a0;
    UnkA80090740 *temp_s3;

    temp_s3 = &D_800EC410.unk8214[arg0->unk4];
    temp_a0 = arg0->unk8;
    if ((u32) (temp_a0 - 0x2A) < 4U) {
        if (arg0->unkA == 0) {
            var_s2 = arg0->unkE;
            arg0->unk2 = 0;
        } else {
            var_s2 = arg0->unk10;
            func_8008FD10(arg0->unkC, arg0);
            arg0->unk2 = 1;
            temp_s3->unk18 |= 0x8000;
        }
        func_80090F34(temp_s3->unkE, var_s2, arg0->unkE, arg0->unk10);
    } else if ((u16) (temp_a0 - 0x2E) < 4U) {
        temp_s0 = arg0->unkA;
        if (temp_s0 == 0) {
            var_s2 = arg0->unkE;
            arg0->unk2 = 0;
        } else if (temp_s0 == 1) {
            var_s2 = arg0->unk10;
            func_8008FD10(arg0->unkC, arg0);
            arg0->unk2 = temp_s0;
            temp_s3->unk18 |= 0x8000;
        } else {
            var_s2 = arg0->unk12;
            arg0->unk2 = 2;
        }
        if (arg0->unkE >= 0 && arg0->unk10 >= 0 && arg0->unk12 >= 0) {
            temp_v1 = temp_s3->unkE;
            if (temp_v1 >= 0) {
                func_80015CE8(D_800B4E24 + (temp_v1 << 5), var_s2);
            }
        }
    }
    return 0;
}
