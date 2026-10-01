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
s32 LibCd_cd_read_retry_80110B0C(s32 arg0) {
    u8 buf[8];
    u8 m;

    CdSyncCallback_8010DFB4(0);
    CdReadyCallback_8010DFC8(0);
    if (D_80117A2C_cdReadState.unk30 & 1) {
        CdDataCallback_8010E3F8(0);
    }
    if (CdStatus_8010DE30() & 0x10) {
        if (!(func_80110F90(-1) & 0x3F)) {
            func_8010FD20(D_80100CB0_cdShellOpenStr);
        }
        CdControlF_8010E118(1, 0);
        D_80117A2C_cdReadState.unk1C = func_80110F90(-1);
        D_80117A2C_cdReadState.unk14 = -1;
        return D_80117A2C_cdReadState.unk14;
    }
    if (arg0) {
        func_8010FD20(D_80100CC8_cdRetryStr);
        ((s32 (*)(s32, u8 *, float))CdControl_8010DFDC)(9, 0, 0);
        if (CdControl_8010DFDC(2, (u8 *)CdLastPos_8010DE60(), 0) == 0) {
            D_80117A2C_cdReadState.unk14 = -1;
            return D_80117A2C_cdReadState.unk14;
        }
    }
    CdFlush_8010DED8();
    m = D_80117A2C_cdReadState.unkC;
    buf[0] = m;
    if (m != CdMode_8010DE40() || arg0) {
        if (CdControl_8010DFDC(0xE, buf, 0) == 0) {
            return D_80117A2C_cdReadState.unk14 = -1;
        }
    }
    D_80117A2C_cdReadState.unk20 = CdPosToInt_8010E540(CdLastPos_8010DE60());
    CdReadyCallback_8010DFC8((s32)T_801107E0);
    if (D_80117A2C_cdReadState.unk30 & 1) {
        CdDataCallback_8010E3F8((s32)T_80110A40);
    }
    D_80117A2C_cdReadState.unk8 = D_80117A2C_cdReadState.unk4;
    CdControlF_8010E118(6, 0);
    D_80117A2C_cdReadState.unk14 = D_80117A2C_cdReadState.unk0;
    D_80117A2C_cdReadState.unk18 = func_80110F90(-1);
    return D_80117A2C_cdReadState.unk14;
}
