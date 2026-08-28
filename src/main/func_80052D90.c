#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    u8 pad28[0x4];
    s32 unk2C;
    u8 pad30[0x50];
    u8 unk80;
    u8 pad81[0x13];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
} Struct80052D90;

extern s32 func_80055AC0(Struct80052D90 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s16 func_80056364(Struct80052D90 *arg0, s32 arg1);

void func_80052D90(Struct80052D90 *arg0) {
    s32 dx;
    s32 dy;

    func_80055AC0(arg0, arg0->unk9A, arg0->unk9E, 8);
    func_80056364(arg0, 0x40);
    dx = arg0->unk9A - arg0->unk24;
    dy = arg0->unk9E - arg0->unk2C;
    if (((dx * dx) + (dy * dy)) < 0x400) {
        arg0->unk80 = 1;
        arg0->unk98 = 0;
        arg0->unk96 = 0;
        arg0->unk94 = 0;
    }
}
