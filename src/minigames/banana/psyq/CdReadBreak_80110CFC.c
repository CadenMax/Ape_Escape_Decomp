#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0x14 - 0xC];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} CdState;

extern CdState D_80117A2C_cdReadState;
extern void CdDataSync_8010E41C(s32);
extern void CdSyncCallback_8010DFB4(s32);
extern void CdReadyCallback_8010DFC8(s32);
extern void CdDataCallback_8010E3F8(s32);
extern s32 CdControlF_8010E118(s32, s32);

// Psy-Q LIBCD cdread.obj: restores the saved sync/ready/data callbacks and issues CdControlF(CdlPause). Twin of main's CdReadBreak at 0x80027D70 (tools/psyq_names.json); the v41 LIBCD cdread.o symbol table names it CdReadBreak too.
void CdReadBreak_80110CFC(void) {
    CdState *p;
    if (D_80117A2C_cdReadState.unk30 & 1) {
        CdDataSync_8010E41C(0);
    }
    p = &D_80117A2C_cdReadState;
    p->unk14 = 0;
    do {
        CdSyncCallback_8010DFB4(D_80117A2C_cdReadState.unk24);
        CdReadyCallback_8010DFC8(D_80117A2C_cdReadState.unk28);
    } while (0);
    if (D_80117A2C_cdReadState.unk30 & 1) {
        CdDataCallback_8010E3F8(p->unk2C);
    }
    CdControlF_8010E118(9, 0);
}
