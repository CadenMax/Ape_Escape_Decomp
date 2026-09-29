#include "ctx.h"

typedef struct UnkE53E0 {
    u8 unk0[0x158];
    s32 unk158;
    s32 unk15C;
    s32 unk160;
} UnkE53E0;

extern s16 D_8013AF8E;
extern s32 D_800E5548;
extern s32 D_8013F2B8;
extern UnkE53E0 D_800E53E0;
extern s16 D_8013F614[];

extern void Sound_PlaySE_800878D0(s32);
extern void func_8013CD3C(s32, s32);

s32 func_8013E32C(void) {
    s16 temp_s0;
    s32 flags;

    temp_s0 = D_8013AF8E;
    if (temp_s0 != 1) {
        return 0;
    }

    if (D_800E5548 == 0x1000) {
        Sound_PlaySE_800878D0(0);
        D_8013F2B8 -= 1;
        if (D_8013F2B8 < 0) {
            D_8013F2B8 = temp_s0;
        }
    }
    if (D_800E5548 == 0x4000) {
        Sound_PlaySE_800878D0(0);
        D_8013F2B8 += 1;
        if (D_8013F2B8 >= 2) {
            D_8013F2B8 = 0;
        }
    }

    flags = D_800E53E0.unk160 & D_800E53E0.unk158;
    if (flags & 0x800) {
        Sound_PlaySE_800878D0(1);
        return 1;
    }
    if (flags & 0x20) {
        Sound_PlaySE_800878D0(3);
        if (D_8013F2B8 == 0) {
            if (D_8013F614[0] > D_8013F614[6]) {
                func_8013CD3C(0x1F, 0);
            } else {
                func_8013CD3C(0x31, 0);
            }
        } else {
            func_8013CD3C(0x28, 0);
        }
    }
    return 0;
}
