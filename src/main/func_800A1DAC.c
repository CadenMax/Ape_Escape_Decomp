#include "ctx.h"

typedef struct {
    u16 unk0;
    u8 pad2[0x20];
    u16 unk22;
    u8 pad24[0x42];
} Struct800E08B0;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct800E1240;

extern Struct800E08B0 D_800E08B0[];
extern Struct800E1240 D_800E1240[];

s32 func_800A1DAC(s16 arg0) {
    s16 i;

    if ((arg0 & 0xFF80) == 0) {
        if (D_800E1240[arg0].unk0 == 1) {
            for (i = 0; i < 0x18; i++) {
                if (D_800E08B0[i].unk0 == 1 && D_800E08B0[i].unk22 == arg0) {
                    return -1;
                }
            }
            D_800E1240[arg0].unk0 = 0;
            D_800E1240[arg0].unk4 = 0;
            D_800E1240[arg0].unk8 = 0;
            return 0;
        }
    }
    return -1;
}
