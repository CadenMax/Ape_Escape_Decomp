#include "ctx.h"

typedef struct {
    u8 pad0[0x7E];
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    u8 pad81[0x27];
    s16 unkA8;
    u8 padAA[0x38];
    u16 unkE2;
} Struct80053008;

typedef struct {
    u8 pad0[0x1A];
    s8 unk1A;
    u8 pad1B[1];
    s8 unk1C;
} Struct800E7890;

extern Struct800E7890 D_800E7890_zakoCtl;

extern void func_80055C20(Struct80053008 *arg0, s32 arg1);
extern s16 func_80056364(Struct80053008 *arg0, s32 arg1);
extern void func_80052F48(Struct80053008 *arg0);
extern s32 func_80055390(Struct80053008 *arg0, s32 arg1);
extern s32 func_80056DE4(Struct80053008 *arg0, s32 arg1, s16 arg2, s16 arg3);
extern void func_80052EF4(Struct80053008 *arg0);

void func_80053008(Struct80053008 *arg0) {
    s32 var_s1;

    var_s1 = 0x28;
    func_80055C20(arg0, arg0->unkA8 >> 3);
    func_80056364(arg0, 0x40);
    func_80052F48(arg0);
    if (func_80055390(arg0, 0) != 0) {
        arg0->unk80 = 4;
    }
    if (arg0->unk7E == 0x49) {
        if ((arg0->unkE2 & 1) == 0) {
            return;
        }
        var_s1 = 0x14;
    }
    if (func_80056DE4(arg0, var_s1, D_800E7890_zakoCtl.unk1A + 0xA, -0x15 - D_800E7890_zakoCtl.unk1C) != 0) {
        func_80052EF4(arg0);
    }
}
