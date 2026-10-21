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

extern s32 CdControl(s32 arg0, void *arg1, s32 arg2);
extern void VSync(s32 arg0);
extern s32 CdReadyCallback(void *arg0);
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
    } while (CdControl(0xE, &mode, 0) == 0);

    VSync(3);

    do {
    } while (CdControl(6, file, 0) == 0);

    D_8013C7EC_savedReadyCallback = CdReadyCallback(&Cutscene_CdReadCallback_8013AF00);
}
