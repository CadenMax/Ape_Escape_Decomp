#include "ctx.h"
#include "cd.h"

extern CdManager D_800E3950_cd;
extern u8 D_800A42B0_strCdGetSectorError[];

extern void func_80024488(s32, s32);
extern void func_80024098(s32);
extern void func_800A3800(u8 *);

void Cd_ReadyCallback_800128C8(s32 status) {
    s32 left;
    s32 mode;

    mode = status & 0xFF;
    if (mode == 1) {
        func_80024488(D_800E3950_cd.readPtr, 0x200);
        left = D_800E3950_cd.readLeft - 1;
        D_800E3950_cd.readPtr += 0x800;
        D_800E3950_cd.readLeft = left;
        if (left <= 0) {
            func_80024098(0);
            if (D_800E3950_cd.readFlag != 0) {
                *D_800E3950_cd.readFlag = mode;
            }
            D_800E3950_cd.state = 0x50000;
        }
    } else {
        func_800A3800(D_800A42B0_strCdGetSectorError);
    }
}
