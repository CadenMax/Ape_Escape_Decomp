#include "ctx.h"

typedef struct {
    char pad00[0x30];
    s16 unk30;
    char pad32[0x0F];
    u8 unk41;
} StructE6990;

extern StructE6990 D_800E6990_cameraCtl;
extern void func_8004BB88(s32, s32, s32);
extern void func_80048768(void);

void func_8004BC7C(void) {
    func_8004BB88(1, 0, 0);
    D_800E6990_cameraCtl.unk41 = 1;
    D_800E6990_cameraCtl.unk30 = 0;
    func_80048768();
}
