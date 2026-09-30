#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];

extern s32 Zako_FindSlotByType_800569E4(s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);

void func_8013D000(s32 arg0) {
    s32 idx;

    idx = Zako_FindSlotByType_800569E4(0x64, 1);
    if (idx != -1) {
        Zako_Kill_80051EB8(&D_800E6A20_zako[idx], 0);
    }
    idx = Zako_FindSlotByType_800569E4(0x65, 1);
    if (idx != -1) {
        Zako_Kill_80051EB8(&D_800E6A20_zako[idx], 0);
    }
    idx = Zako_FindSlotByType_800569E4(0x51, 1);
    if (idx != -1) {
        Zako_Kill_80051EB8(&D_800E6A20_zako[idx], 0);
    }
}
