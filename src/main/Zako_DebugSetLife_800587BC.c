#include "ctx.h"
#include "zako.h"

typedef struct Unk800E7890 {
    u8 unk00[0x10];
    s16 unk10;
} Unk800E7890;

extern Zako D_800E6A20_zako[];
extern Unk800E7890 D_800E7890_zakoCtl;

s32 Zako_DebugSetLife_800587BC(s32 arg0) {
    s32 i;

    if (arg0 == 0) {
        return 0;
    }
    for (i = 0; i < D_800E7890_zakoCtl.unk10; i++) {
        D_800E6A20_zako[i].life = arg0;
    }
    return 0;
}
