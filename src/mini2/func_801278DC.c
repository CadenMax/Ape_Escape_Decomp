#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Unk8016ED00;

typedef struct {
    u16 unk0;
    u8 pad4[0x20];
    u16 unk22;
    u8 pad42[0x42];
} Unk8016E370;

extern Unk8016ED00 D_8016ED00[];
extern Unk8016E370 D_8016E370[];

s32 func_801278DC(s16 arg0) {
    s16 i;

    if (((arg0 & 0xFF80) == 0) && (D_8016ED00[arg0].unk0 == 1)) {
        for (i = 0; i < 0x18; i++) {
            if ((D_8016E370[i].unk0 == 1) && (D_8016E370[i].unk22 == arg0)) {
                return -1;
            }
        }
        D_8016ED00[arg0].unk0 = 0;
        D_8016ED00[arg0].unk4 = 0;
        D_8016ED00[arg0].unk8 = 0;
        return 0;
    }
    return -1;
}
