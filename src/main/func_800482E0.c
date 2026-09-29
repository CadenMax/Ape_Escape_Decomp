#include "ctx.h"

typedef struct {
    u8 unk0[0x8158];
    u16 unk8158;
} UnkD_800EC410;

extern UnkD_800EC410 D_800EC410;
extern u8 D_800E69C8;

extern void func_8004B61C(void);
extern void func_8004B5B0(s32, s32);
extern s32 RCCar_CameraFollows_8004A998(void);
extern void func_8004AA78(s32);
extern s32 func_8004A960(void);
extern void func_8013D000(s32);
extern s32 func_8005AC48(s32);
extern void func_80049614(s32, s32);

void func_800482E0(s32 arg0) {
    if (D_800EC410.unk8158 == 3) {
        func_8004B61C();
        return;
    }
    if (D_800EC410.unk8158 == 1) {
        func_8004B5B0(1, arg0);
        return;
    }
    if (RCCar_CameraFollows_8004A998() != 0) {
        func_8004AA78(arg0);
        return;
    }
    if (func_8004A960() != 0) {
        func_8013D000(arg0);
        return;
    }
    if ((func_8005AC48(arg0) == 0) && (D_800E69C8 != 1)) {
        func_80049614(arg0, 0);
    }
}
