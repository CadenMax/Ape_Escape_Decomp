// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_CdMode_8010DE40
#include "ctx.h"
#include "mini3_libcd.h"

// Declared as returning s32 (the definition returns u8): the shipped code in this file needs it.
s32 CdMode_8010DE40(void);

extern volatile CdReadState D_80117A2C_cdReadState;
extern char D_80100CB0_cdShellOpenStr[];
extern char D_80100CC8_cdRetryStr[];
extern void T_801107E0();
extern void T_80110A40();
extern u8 CdStatus_8010DE30(void);
extern s32 VSync(s32);
extern s32 puts(char *);
extern s32 CdControlF_8010E118(u8 com, u8 *param);
extern void CdFlush_8010DED8(void);

// Psy-Q LIBCD cdread.obj internal, a close variant of main's LIBCD_CDREAD_378 (0.95 op match, 124 vs 122 instructions): the read (re)start routine; prints 'CdRead: Shell open...' and 'CdRead: retry...'.
s32 LibCd_cd_read_retry_80110B0C(s32 retry) {
    u8 buf[8];
    u8 m;

    CdSyncCallback_8010DFB4(0);
    CdReadyCallback_8010DFC8(0);

    if (D_80117A2C_cdReadState.readMode & 1) {
        CdDataCallback_8010E3F8(0);
    }

    if (CdStatus_8010DE30() & 0x10) {
        if (!(VSync(-1) & 0x3F)) {
            puts(D_80100CB0_cdShellOpenStr);
        }

        CdControlF_8010E118(1, 0);
        D_80117A2C_cdReadState.startTime = VSync(-1);
        D_80117A2C_cdReadState.remain = -1;
        return D_80117A2C_cdReadState.remain;
    }

    if (retry) {
        puts(D_80100CC8_cdRetryStr);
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
    D_80117A2C_cdReadState.lastTime = VSync(-1);
    return D_80117A2C_cdReadState.remain;
}
