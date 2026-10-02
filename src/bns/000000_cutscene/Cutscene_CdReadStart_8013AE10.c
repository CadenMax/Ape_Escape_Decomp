#include "ctx.h"

typedef struct Unk8013AE10 {
    s32 pos;                            // CdlFILE.pos (CdlLOC)
    s32 size;                           // CdlFILE.size, bytes to read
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

void Cutscene_CdReadStart_8013AE10(s32 dst, Unk8013AE10 *file) {
    s32 mode;

    while (D_8013C7D0_cdReadBusy != 0) {
    }
    D_8013C7D0_cdReadBusy = 1;
    D_8013C7E0_cdReadSectors = (s32) ((u32) (file->size + 0x7FF) >> 11);
    D_8013C7E8_cdReadLastSize = (file->size & 0x7FF) ? file->size - ((D_8013C7E0_cdReadSectors - 1) << 11) : 0;
    D_8013C7E4_cdReadDst = dst;
    mode = 0x80;
    do {
    } while (func_800240AC(0xE, &mode, 0) == 0);
    func_8002E540(3);
    do {
    } while (func_800240AC(6, file, 0) == 0);
    D_8013C7EC_savedReadyCallback = func_80024098(&Cutscene_CdReadCallback_8013AF00);
}
