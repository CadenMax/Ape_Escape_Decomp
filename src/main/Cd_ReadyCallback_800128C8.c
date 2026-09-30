#include "ctx.h"

typedef struct Unk800E3950 {
    s32 unk0;
    s8 pad4[0x48];
    s32 unk4C;
    s8 pad50[0x8];
    s8 *unk58;
    s8 pad5C[0x4];
    s32 unk60;
} Unk800E3950;

extern Unk800E3950 D_800E3950_cd;
extern u8 D_800A42B0_strCdGetSectorError[];

extern void func_80024488(s32, s32);
extern void func_80024098(s32);
extern void func_800A3800(u8 *);

void Cd_ReadyCallback_800128C8(s32 status) {
    s32 left;
    s32 mode;

    mode = status & 0xFF;
    if (mode == 1) {
        func_80024488(D_800E3950_cd.unk4C, 0x200);
        left = D_800E3950_cd.unk60 - 1;
        D_800E3950_cd.unk4C += 0x800;
        D_800E3950_cd.unk60 = left;
        if (left <= 0) {
            func_80024098(0);
            if (D_800E3950_cd.unk58 != 0) {
                *D_800E3950_cd.unk58 = mode;
            }
            D_800E3950_cd.unk0 = 0x50000;
        }
    } else {
        func_800A3800(D_800A42B0_strCdGetSectorError);
    }
}
