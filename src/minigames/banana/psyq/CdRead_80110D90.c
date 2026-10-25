#include "ctx.h"

typedef struct {
    s32 sectors;                        // sectors to read (CdRead arg, LIBCD.H)
    s32 buf;                            // destination buffer (CdRead arg, LIBCD.H)
    s32 addr;                           // where the next sector goes (buf + done * sector size)
    s32 mode;                           // CD mode byte (CdRead arg, LIBCD.H); sent with CdlSetmode
    s32 sectorWords;                    // words per sector: 0x200 / 0x249 / 0x246 by mode & 0x30
    s32 remain;                         // sectors left; -1 = error (CdReadSync result)
    s32 lastTime;                       // VSync count at the last sector (retry after 60)
    s32 startTime;                      // VSync count at the start (fail after 0x4B0)
    s32 pos;                            // expected sector number (CdPosToInt of CdLastPos, +1 per sector)
    s32 oldSyncCb;                      // CdSyncCallback saved by CdRead, restored by CdReadBreak
    s32 oldReadyCb;                     // CdReadyCallback saved/restored
    s32 oldDataCb;                      // CdDataCallback saved/restored when readMode & 1
    s32 readMode;                       // CdReadMode value; & 1 = data callback used
} Struct80117A2C;

extern volatile Struct80117A2C D_80117A2C_cdReadState;
extern s32 CdSyncCallback_8010DFB4(s32);
extern s32 CdReadyCallback_8010DFC8(s32);
extern s32 CdDataCallback_8010E3F8(s32);
extern s32 VSync(s32);
extern u8 CdStatus_8010DE30(void);
// Called through a cast where the bytes need it: calls that pass a pointer as an integer (or the reverse).
extern s32 CdControlB_8010E24C(u8 com, u8 *param, u8 *result);
extern s32 LibCd_cd_read_retry_80110B0C(s32);

s32 CdRead_80110D90(s32 sectors, s32 buf, s32 mode) {
    volatile Struct80117A2C *p;
    volatile Struct80117A2C *q = &D_80117A2C_cdReadState;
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
