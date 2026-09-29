#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct800B21B0;

typedef struct {
    u8  unk0[0x812C];
    u16 unk812C;
} Struct800EC410;

extern Struct800B21B0 D_800B21B0;
extern Struct800B21B0 D_800B21B4;
extern Struct800EC410 D_800EC410;

extern void Sound_StopSE_80088144(s32, s16);
extern void func_8013FB20(s32);
extern void func_80086860(s32);

s32 func_8007298C(void) {
    if (D_800B21B0.unk2 != 0) {
        Sound_StopSE_80088144(0x16, D_800B21B0.unk0);
        D_800B21B0.unk2 = 0;
    }
    if (D_800B21B4.unk2 != 0) {
        Sound_StopSE_80088144(0xAD, D_800B21B4.unk0);
        D_800B21B4.unk2 = 0;
    }
    if (D_800EC410.unk812C == 0x1B) {
        func_8013FB20(0);
    }
    func_80086860(0);
    return 0;
}
