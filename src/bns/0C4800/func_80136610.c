#include "ctx.h"
#include "game.h"

typedef struct MenuState {
    u8 unk00[0x1D];
    u8 unk1D;
    u8 unk1E[0x37];
    u8 unk55;
} MenuState;

extern MenuState D_8013FC38;
extern Game D_800EC410;

extern char T_8013EAD0[];
extern char D_8013EAD4[];
extern char D_8013EADC[];
extern char D_8013EAEC[];
extern char D_8013EAF0[];

extern void func_80138390(int);
extern void func_801383A8(int x, int y, const char *s, int color);
extern void func_8013850C(int, int, char *, int);

void func_80136610(void) {
    func_80138390(0);
    func_801383A8(0x60, 0x3C, T_8013EAD0, 0x808080);
    if (D_8013FC38.unk1D == 0) {
        func_801383A8(0x50, 0x7E, D_8013EAD4, 0x808080);
        func_801383A8(0x26, 0x8A, D_8013EADC, 0x808080);
    }
    func_80138390(1);
    func_801383A8(0x108, 0x3C, D_8013EAEC, 0x808080);
    if (D_8013FC38.unk55 == 0) {
        func_801383A8(0xFC, 0x7E, D_8013EAD4, 0x808080);
        func_801383A8(0xD2, 0x8A, D_8013EADC, 0x808080);
    }
    if (D_800EC410.frame & 0x20) {
        func_80138390(2);
        func_8013850C(0x78, 0xC8, D_8013EAF0, 0x808080);
    }
}
