#include "ctx.h"

extern void func_80138390(int);
extern void func_801383A8(int x, int y, const char *s, int color);
extern void func_8013E978(int x, int y, int val);
extern const char D_8013F008[];
extern const char D_8013EBA0[];
extern const char D_8013EBAC[];
extern int D_8013F420[];

void func_8013EA18(void) {
    func_80138390(2);
    func_801383A8(0x7E, 0x34, D_8013F008, 0x808080);
    func_80138390(0);
    func_801383A8(0x7E, 0x4A, D_8013EBA0, 0x808080);
    func_8013E978(0x66, 0x62, D_8013F420[11]);
    func_80138390(0);
    func_801383A8(0x48, 0x8C, D_8013EBAC, 0x808080);
    func_8013E978(0x66, 0xA4, D_8013F420[12]);
}
