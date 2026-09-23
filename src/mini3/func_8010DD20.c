#include "ctx.h"

extern s32 func_8010DE6C(s32);
extern void func_8010DFB4(void *);
extern void func_8010DFC8(void *);
extern void func_80110F58(void *);
extern void func_80110F6C(s32);
extern void func_8010B550(char *);
extern void func_8010DE20(u32, s32);
extern char D_80100818[];

static void D_8010DDA4(u8 intr, u8 *result);
static void D_8010DDCC(u8 intr, u8 *result);
static void D_8010DDF4(u8 intr, u8 *result);

s32 func_8010DD20(void) {
    s32 i;

    i = 4;
loop:
    if (func_8010DE6C(1) != 1) {
        if (--i != -1) goto loop;
        func_8010B550(D_80100818);
        return 0;
    }
    func_8010DFB4(D_8010DDA4);
    func_8010DFC8(D_8010DDCC);
    func_80110F58(D_8010DDF4);
    func_80110F6C(0);
    return 1;
}

static void D_8010DDA4(u8 intr, u8 *result) {
    func_8010DE20(0xF0000003, 0x20);
}

static void D_8010DDCC(u8 intr, u8 *result) {
    func_8010DE20(0xF0000003, 0x40);
}

static void D_8010DDF4(u8 intr, u8 *result) {
    func_8010DE20(0xF0000003, 0x40);
}
