#include "ctx.h"
#include "mini3_libcd.h"

extern volatile CdReadState D_80117A2C_cdReadState;
extern s32 CdSyncCallback_8010DFB4(s32);
extern s32 CdReadyCallback_8010DFC8(s32);
extern s32 CdDataCallback_8010E3F8(s32);
extern s32 VSync(s32);
extern u8 CdStatus_8010DE30(void);
// Called through a cast where the bytes need it: calls that pass a pointer as an integer (or the reverse).
extern s32 CdControlB_8010E24C(u8 com, u8 *param, u8 *result);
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
        ((s32 (*)(s32, s32, float))CdControlB_8010E24C)(9, 0, 0);
    }

    return LibCd_cd_read_retry_80110B0C(0) > 0;
}
