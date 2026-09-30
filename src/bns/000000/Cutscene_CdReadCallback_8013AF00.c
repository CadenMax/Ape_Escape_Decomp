#include "ctx.h"

extern s32 D_8013C7D0;
extern s32 D_8013C7E0;
extern s32 D_8013C7E4;
extern s32 D_8013C7E8;
extern s32 D_8013C7EC;

extern void func_80024488(s32, s32);
extern void func_80024098(s32);

void Cutscene_CdReadCallback_8013AF00(u8 arg0) {
    if (arg0 == 1) {
        if (D_8013C7E0 != 1) {
            func_80024488(D_8013C7E4, 0x200);
            D_8013C7E4 += 0x800;
        } else {
            func_80024488(D_8013C7E4, D_8013C7E8);
            D_8013C7E4 += D_8013C7E8 * 4;
        }
        D_8013C7E0 -= 1;
        if (D_8013C7E0 == 0) {
            func_80024098(D_8013C7EC);
            D_8013C7D0 = 0;
        }
    }
}
