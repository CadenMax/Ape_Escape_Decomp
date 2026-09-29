#include "ctx.h"

typedef struct Obj {
    u8 pad[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Obj;

extern u32 D_800EC410;
extern u16 D_800AE9D0;

extern void func_80052058(Obj *, s32);
extern void func_80070BD0(s32 *, s32, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_PlaySE_80055424(Obj *, s32);

void func_8013F7F8(Obj *arg0, s32 arg1) {
    if (arg1 != 0) {
        func_80052058(arg0, 0x12);
    } else {
        func_80052058(arg0, 0xA7);
    }
    func_80070BD0(&arg0->unk24, 1, 0, 0xC8);
    if (Player_WithinXZ_80057114(arg0->unk24, arg0->unk2C, 0x600) != 0) {
        if (D_800EC410 == (D_800EC410 / 5) * 5) {
            Obj_PlaySE_80055424(arg0, 0x5B);
        } else {
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            if (((D_800AE9D0 >> 8) & 3) == 0) {
                Obj_PlaySE_80055424(arg0, 0x5B);
            }
        }
    }
}
