#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} Struct80117A2C;

extern volatile Struct80117A2C D_80117A2C_cdReadState;
extern s32 CdSyncCallback_8010DFB4(s32);
extern s32 CdReadyCallback_8010DFC8(s32);
extern s32 CdDataCallback_8010E3F8(s32);
extern s32 func_80110F90(s32);
extern s32 CdStatus_8010DE30(void);
extern s32 CdControlB_8010E24C(s32, s32, s32);
extern s32 LibCd_cd_read_retry_80110B0C(s32);

s32 CdRead_80110D90(s32 arg0, s32 arg1, s32 arg2) {
    volatile Struct80117A2C *p;
    volatile Struct80117A2C *q = &D_80117A2C_cdReadState;
    q->unkC = arg2;
    switch (q->unkC & 0x30) {
    case 0:
        q->unk10 = 0x200;
        break;
    case 0x20:
        q->unk10 = 0x249;
        break;
    default:
        (&D_80117A2C_cdReadState)[0].unk10 = 0x246;
        break;
    }
    p = &D_80117A2C_cdReadState;
    p->unkC |= 0x20;
    p->unk4 = arg1;
    p->unk0 = arg0;
    p->unk24 = CdSyncCallback_8010DFB4(0);
    p->unk28 = CdReadyCallback_8010DFC8(0);
    if (p->unk30 & 1) {
        p->unk2C = CdDataCallback_8010E3F8(0);
    }
    p->unk1C = func_80110F90(-1);
    if (CdStatus_8010DE30() & 0xE0) {
        ((s32 (*)(s32, s32, float))CdControlB_8010E24C)(9, 0, 0);
    }
    return LibCd_cd_read_retry_80110B0C(0) > 0;
}
