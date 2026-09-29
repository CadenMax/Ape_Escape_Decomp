#include "ctx.h"

typedef struct Unk800E53E0 {
    char unk0[0x168];
    s32 unk168;
} Unk800E53E0;

extern Unk800E53E0 D_800E53E0;
extern s16 D_8013AF82;
extern s16 D_8013AF8E;

extern void func_8014001C(s16);
extern void Sound_PlaySE_800878D0(s32);
extern s32 func_8013A418(void);

s32 func_80139F20(void) {
    s32 ret;

    func_8014001C(D_8013AF82);
    if (D_8013AF8E != 1) {
        ret = 0;
    } else {
        if (D_800E53E0.unk168 == 0x1000) {
            Sound_PlaySE_800878D0(0);
            D_8013AF82 = D_8013AF82 == 0;
        }
        if (D_800E53E0.unk168 == 0x4000) {
            Sound_PlaySE_800878D0(0);
            D_8013AF82 = D_8013AF82 == 0;
        }
        if (func_8013A418() == 0) {
            ret = 0;
        } else {
            Sound_PlaySE_800878D0(3);
            ret = D_8013AF82 + 1;
        }
    }
    return ret;
}
