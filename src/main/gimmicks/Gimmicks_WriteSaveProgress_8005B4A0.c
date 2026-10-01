#include "ctx.h"

typedef struct Unk800B90F0 {
    s16 unk0;
    u8 pad2[0x4];
    s16 unk6;
    u8 pad8[0x6];
    s16 unkE;
    s16 unk10;
    u8 pad12[0x6];
    s16 unk18;
    u8 pad1A[0x4];
} Unk800B90F0;

extern Unk800B90F0 D_800B90F0_gimmickSaves[64];

extern void Save_SetFlag_800963D4(s16);
extern void Save_SetProgressByte_80096440(s16, s16);

s32 Gimmicks_WriteSaveProgress_8005B4A0(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        if (D_800B90F0_gimmickSaves[i].unk0 >= 0) {
            if (D_800B90F0_gimmickSaves[i].unk6 == 0x22) {
                if (D_800B90F0_gimmickSaves[i].unk10 != 0) {
                    Save_SetFlag_800963D4(D_800B90F0_gimmickSaves[i].unk18);
                }
            }
            if (D_800B90F0_gimmickSaves[i].unk6 == 0x32) {
                Save_SetProgressByte_80096440(D_800B90F0_gimmickSaves[i].unk10, D_800B90F0_gimmickSaves[i].unkE);
            }
        }
    }
    return 0;
}
