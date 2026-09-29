#include "ctx.h"

typedef struct Unk800E6A20 {
    u8 unk00[0x81];
    s8 unk81;
    u8 unk82[0x62];
} Unk800E6A20;

typedef struct Unk800E7890 {
    u8 unk00[0x10];
    s16 unk10;
} Unk800E7890;

extern Unk800E6A20 D_800E6A20_zako[];
extern Unk800E7890 D_800E7890_zakoCtl;

s32 func_800587BC(s32 arg0) {
    s32 i;

    if (arg0 == 0) {
        return 0;
    }
    for (i = 0; i < D_800E7890_zakoCtl.unk10; i++) {
        D_800E6A20_zako[i].unk81 = arg0;
    }
    return 0;
}
