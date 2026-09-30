#include "ctx.h"

extern s32 D_8013C7D0_cdReadBusy;
extern s32 D_8013C7E0_cdReadSectors;
extern s32 D_8013C7E4_cdReadDst;
extern s32 D_8013C7E8_cdReadLastSize;
extern s32 D_8013C7EC_savedReadyCallback;

extern void func_80024488(s32, s32);
extern void func_80024098(s32);

void Cutscene_CdReadCallback_8013AF00(u8 arg0) {
    if (arg0 == 1) {
        if (D_8013C7E0_cdReadSectors != 1) {
            func_80024488(D_8013C7E4_cdReadDst, 0x200);
            D_8013C7E4_cdReadDst += 0x800;
        } else {
            func_80024488(D_8013C7E4_cdReadDst, D_8013C7E8_cdReadLastSize);
            D_8013C7E4_cdReadDst += D_8013C7E8_cdReadLastSize * 4;
        }
        D_8013C7E0_cdReadSectors -= 1;
        if (D_8013C7E0_cdReadSectors == 0) {
            func_80024098(D_8013C7EC_savedReadyCallback);
            D_8013C7D0_cdReadBusy = 0;
        }
    }
}
