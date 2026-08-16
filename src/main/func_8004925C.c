#include "ctx.h"

typedef struct Struct4925C {
    u8 pad0[0xC];
    s16 unkC;
    u8 pad0E[0x30 - 0xE];
    u8 unk30;
    u8 unk31;
    u8 unk32;
    u8 unk33;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    u8 pad38[0x6C - 0x38];
    s16 unk6C;
    s16 unk6E;
} Struct4925C;

typedef struct StructE53E0 {
    u8 pad0[0xA2];
    s8 unkA2;
    s8 unkA3;
    u8 padA4[0x180 - 0xA4];
    u16 unk180;
} StructE53E0;

typedef struct StructE5538 {
    u32 unk0;
} StructE5538;

extern s32 func_8005DCA8(void);
extern u8 D_800E69C8;
extern StructE53E0 D_800E53E0;
extern StructE5538 D_800E5538;

void func_8004925C(Struct4925C *arg0) {
    s32 var_s1;
    s32 var_s2;
    s16 temp;
    u16 *scratch;

    scratch = (u16 *)0x1F800000;
    var_s1 = 0;
    var_s2 = 0;
    if (func_8005DCA8() != 0) {
        if ((D_800E69C8 == 1) && (D_800E53E0.unk180 >= 0x65)) {
            var_s1 = D_800E53E0.unkA2;
            var_s2 = D_800E53E0.unkA3;
        }
        arg0->unk6E = 0;
        if ((var_s1 != 0) || ((arg0->unk34 == 0) && (arg0->unk32 == 0))) {
            if ((D_800E5538.unk0 & 0x2000) || (var_s1 > 0)) {
                arg0->unk6E = 0x22;
                arg0->unk30 = 0;
                arg0->unk37 = 0;
            } else if ((D_800E5538.unk0 & 0x8000) || (var_s1 < 0)) {
                arg0->unk6E = -0x22;
                arg0->unk30 = 0;
                arg0->unk37 = 0;
            }
        }
        arg0->unk6C = 0;
        if ((D_800E5538.unk0 & 0x1000) || (var_s2 > 0)) {
            temp = scratch[0xD] - 0x404;
            arg0->unk6C = -0x30;
            if ((arg0->unkC - 0x30) < temp) {
                arg0->unk6C = temp - (u16)arg0->unkC;
            }
        }
        if ((D_800E5538.unk0 & 0x4000) || (var_s2 < 0)) {
            temp = scratch[0xD] + 0x100;
            arg0->unk6C = 0x30;
            if ((arg0->unkC + 0x30) > temp) {
                arg0->unk6C = temp - (u16)arg0->unkC;
            }
        }
    }
}
