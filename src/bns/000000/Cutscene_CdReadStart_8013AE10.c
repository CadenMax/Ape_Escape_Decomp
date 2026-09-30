#include "ctx.h"

typedef struct Unk8013AE10 {
    s32 unk0;
    s32 unk4;
} Unk8013AE10;

extern volatile s32 D_8013C7D0_cdReadBusy;
extern s32 D_8013C7E0_cdReadSectors;
extern s32 D_8013C7E4_cdReadDst;
extern s32 D_8013C7E8_cdReadLastSize;
extern s32 D_8013C7EC_savedReadyCallback;

extern s32 func_800240AC(s32 arg0, void *arg1, s32 arg2);
extern void func_8002E540(s32 arg0);
extern s32 func_80024098(void *arg0);
extern void Cutscene_CdReadCallback_8013AF00(void);

void Cutscene_CdReadStart_8013AE10(s32 arg0, Unk8013AE10 *arg1) {
    s32 sp10;

    while (D_8013C7D0_cdReadBusy != 0) {
    }
    D_8013C7D0_cdReadBusy = 1;
    D_8013C7E0_cdReadSectors = (s32) ((u32) (arg1->unk4 + 0x7FF) >> 11);
    D_8013C7E8_cdReadLastSize = (arg1->unk4 & 0x7FF) ? arg1->unk4 - ((D_8013C7E0_cdReadSectors - 1) << 11) : 0;
    D_8013C7E4_cdReadDst = arg0;
    sp10 = 0x80;
    do {
    } while (func_800240AC(0xE, &sp10, 0) == 0);
    func_8002E540(3);
    do {
    } while (func_800240AC(6, arg1, 0) == 0);
    D_8013C7EC_savedReadyCallback = func_80024098(&Cutscene_CdReadCallback_8013AF00);
}
