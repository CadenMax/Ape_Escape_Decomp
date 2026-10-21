#include "ctx.h"

typedef struct Unk800B90F0 {
    s16 used;                           // -1 = free slot
    u8 pad2[0x4];
    s16 type;                           // the saved entry's type
    u8 pad8[0x6];
    s16 unkE;
    s16 unk10;
    u8 pad12[0x6];
    s16 unk18;
    u8 pad1A[0x4];
} Unk800B90F0;

extern Unk800B90F0 D_800B90F0_mechanismSaves[64];

extern void Save_SetFlag_800963D4(s16);
extern void Save_SetProgressByte_80096440(s16, s16);

s32 Mechanisms_WriteSaveProgress_8005B4A0(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        if (D_800B90F0_mechanismSaves[i].used >= 0) {
            // slot unkE/unk10/unk18 are the saved entry's unk8/unkA/unk12: type 0x22 sets save flag unk12 when the saved state is set, type 0x32 writes progress byte unkA = unk8
            if (D_800B90F0_mechanismSaves[i].type == 0x22) {
                if (D_800B90F0_mechanismSaves[i].unk10 != 0) {
                    Save_SetFlag_800963D4(D_800B90F0_mechanismSaves[i].unk18);
                }
            }

            if (D_800B90F0_mechanismSaves[i].type == 0x32) {
                Save_SetProgressByte_80096440(D_800B90F0_mechanismSaves[i].unk10, D_800B90F0_mechanismSaves[i].unkE);
            }
        }
    }

    return 0;
}
