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
} CdState;

extern volatile CdState D_80117A2C_cdReadState;
extern char D_80100CB0_cdShellOpenStr[];
extern char D_80100CC8_cdRetryStr[];
extern void T_801107E0();
extern void T_80110A40();
extern s32 CdSyncCallback_8010DFB4(s32);
extern s32 CdReadyCallback_8010DFC8(s32);
extern s32 CdDataCallback_8010E3F8(s32);
extern s32 CdStatus_8010DE30(void);
extern s32 func_80110F90(s32);
extern s32 func_8010FD20(char *);
extern s32 CdControlF_8010E118(s32, s32);
extern s32 CdControl_8010DFDC(s32, u8 *, u8 *);
extern s32 CdLastPos_8010DE60(void);
extern s32 CdFlush_8010DED8(void);
extern s32 CdMode_8010DE40(void);
extern s32 CdPosToInt_8010E540(s32);

// Psy-Q LIBCD cdread.obj internal, same code as main's LIBCD_CDREAD_378 (0.95 op match): the read (re)start routine; prints 'CdRead: Shell open...' and 'CdRead: retry...'.
s32 LibCd_cd_read_retry_80110B0C(s32 retry) {
    u8 buf[8];
    u8 m;

    CdSyncCallback_8010DFB4(0);
    CdReadyCallback_8010DFC8(0);
    if (D_80117A2C_cdReadState.readMode & 1) {
        CdDataCallback_8010E3F8(0);
    }
    if (CdStatus_8010DE30() & 0x10) {
        if (!(func_80110F90(-1) & 0x3F)) {
            func_8010FD20(D_80100CB0_cdShellOpenStr);
        }
        CdControlF_8010E118(1, 0);
        D_80117A2C_cdReadState.startTime = func_80110F90(-1);
        D_80117A2C_cdReadState.remain = -1;
        return D_80117A2C_cdReadState.remain;
    }
    if (retry) {
        func_8010FD20(D_80100CC8_cdRetryStr);
        ((s32 (*)(s32, u8 *, float))CdControl_8010DFDC)(9, 0, 0);
        if (CdControl_8010DFDC(2, (u8 *)CdLastPos_8010DE60(), 0) == 0) {
            D_80117A2C_cdReadState.remain = -1;
            return D_80117A2C_cdReadState.remain;
        }
    }
    CdFlush_8010DED8();
    m = D_80117A2C_cdReadState.mode;
    buf[0] = m;
    if (m != CdMode_8010DE40() || retry) {
        if (CdControl_8010DFDC(0xE, buf, 0) == 0) {
            return D_80117A2C_cdReadState.remain = -1;
        }
    }
    D_80117A2C_cdReadState.pos = CdPosToInt_8010E540(CdLastPos_8010DE60());
    CdReadyCallback_8010DFC8((s32)T_801107E0);
    if (D_80117A2C_cdReadState.readMode & 1) {
        CdDataCallback_8010E3F8((s32)T_80110A40);
    }
    D_80117A2C_cdReadState.addr = D_80117A2C_cdReadState.buf;
    CdControlF_8010E118(6, 0);
    D_80117A2C_cdReadState.remain = D_80117A2C_cdReadState.sectors;
    D_80117A2C_cdReadState.lastTime = func_80110F90(-1);
    return D_80117A2C_cdReadState.remain;
}
