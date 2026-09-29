#include "ctx.h"

typedef struct Struct80054240Entry {
    u16 unk0;
    u16 unk2;
} Struct80054240Entry;

typedef struct Struct80054240 {
    char unk00[0x5C];
    u16 unk5C;
    char unk5E[0x7F - 0x5E];
    u8 unk7F;
    char unk80[0x88 - 0x80];
    Struct80054240Entry *unk88;
} Struct80054240;

extern void Obj_PlaySE_80055424(Struct80054240 *, s32);
extern s32 Spike_IsWithinBoxXYZ_80056ECC(Struct80054240 *arg0, s32 arg1);
extern u16 D_800AE9D0;

void func_80054240(Struct80054240 *arg0) {
    u16 temp_v0;

    if (arg0->unk7F == 0) {
        if (Spike_IsWithinBoxXYZ_80056ECC(arg0, 0x600) != 0) {
            if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk0 + 8) {
                temp_v0 = (D_800AE9D0 * 5) + 1;
                D_800AE9D0 = temp_v0;
                if ((temp_v0 >> 8) & 1) {
                    Obj_PlaySE_80055424(arg0, 0x70);
                } else {
                    Obj_PlaySE_80055424(arg0, 0x71);
                }
            }
        }
    }
}
