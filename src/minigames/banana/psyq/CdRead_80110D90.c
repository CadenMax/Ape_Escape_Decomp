// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_CdDataCallback_8010E3F8
#include "ctx.h"
#include "mini3_libcd.h"

// Declared as returning s32 (the definition returns void): the shipped code in this file needs it.
s32 CdDataCallback_8010E3F8(s32 cb);

extern volatile CdReadState D_80117A2C_cdReadState;
extern s32 VSync(s32);
extern u8 CdStatus_8010DE30(void);
// Declared as taking com and param as s32 and result as float (the definition takes u8, u8 * and u8 *): the shipped
// code in this file needs it.
s32 CdControlB_8010E24C(s32 com, s32 param, float result);
extern s32 LibCd_cd_read_retry_80110B0C(s32);

s32 CdRead_80110D90(s32 sectors, s32 buf, s32 mode) {
    volatile CdReadState *p;
    volatile CdReadState *q = &D_80117A2C_cdReadState;
    q->mode = mode;
    switch (q->mode & 0x30) {
    case 0:
        q->sectorWords = 0x200;
        break;
    case 0x20:
        q->sectorWords = 0x249;
        break;
    default:
        (&D_80117A2C_cdReadState)[0].sectorWords = 0x246;
        break;
    }

    p = &D_80117A2C_cdReadState;
    p->mode |= 0x20;
    p->buf = buf;
    p->sectors = sectors;
    p->oldSyncCb = CdSyncCallback_8010DFB4(0);
    p->oldReadyCb = CdReadyCallback_8010DFC8(0);

    if (p->readMode & 1) {
        p->oldDataCb = CdDataCallback_8010E3F8(0);
    }

    p->startTime = VSync(-1);

    if (CdStatus_8010DE30() & 0xE0) {
        CdControlB_8010E24C(9, 0, 0);
    }

    return LibCd_cd_read_retry_80110B0C(0) > 0;
}
