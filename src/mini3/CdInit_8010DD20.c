#include "ctx.h"

extern s32 CdReset_8010DE6C(s32);
extern void CdSyncCallback_8010DFB4(void *);
extern void CdReadyCallback_8010DFC8(void *);
extern void CdReadCallback_80110F58(void *);
extern void CdReadMode_80110F6C(s32);
extern void func_8010B550(char *);
extern void func_8010DE20(u32, s32);
extern char D_80100818_cdInitFailedStr[];

static void LibCd_def_cbsync_8010DDA4(u8 intr, u8 *result);
static void LibCd_def_cbready_8010DDCC(u8 intr, u8 *result);
static void LibCd_def_cbread_8010DDF4(u8 intr, u8 *result);

s32 CdInit_8010DD20(void) {
    s32 i;

    i = 4;
loop:
    if (CdReset_8010DE6C(1) != 1) {
        if (--i != -1) goto loop;
        func_8010B550(D_80100818_cdInitFailedStr);
        return 0;
    }
    CdSyncCallback_8010DFB4(LibCd_def_cbsync_8010DDA4);
    CdReadyCallback_8010DFC8(LibCd_def_cbready_8010DDCC);
    CdReadCallback_80110F58(LibCd_def_cbread_8010DDF4);
    CdReadMode_80110F6C(0);
    return 1;
}

static void LibCd_def_cbsync_8010DDA4(u8 intr, u8 *result) {
    func_8010DE20(0xF0000003, 0x20);
}

static void LibCd_def_cbready_8010DDCC(u8 intr, u8 *result) {
    func_8010DE20(0xF0000003, 0x40);
}

static void LibCd_def_cbread_8010DDF4(u8 intr, u8 *result) {
    func_8010DE20(0xF0000003, 0x40);
}
