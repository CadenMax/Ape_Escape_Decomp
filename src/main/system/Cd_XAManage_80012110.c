#include "ctx.h"
#include "cd.h"

typedef struct {
    s32 start;                          // XA start sector (int; CdIntToPos turns it into the CdlReadS position)
    s32 length;                         // sectors played before it stops / loops
    u8  unk8;
    u8  unk9;
    u8  flags;                          // bit 0 double speed, bit 1 loop, bits 2-3 CD volume
    u8  unkB;
} Struct8610;

extern CdManager D_800E3950_cd;
extern Struct8610 D_800A8610_xaTracks[];
extern char D_800A41C0_strGetLocPError[];
extern char D_800A41D8_strXaManageResult[];
extern char D_800A41F0_strXaManageNoIntr[];
extern char D_800A4204_strCdDiskErrorStatus[];

extern s32 func_80024044(s32, s32);
extern s32 func_800240AC(s32, s32, u8 *);
extern s32 func_80025D84(u8 *);
extern void func_800A3800();
extern void Cd_PlayXA_80011F6C(s32);

// XA audio stream manager, called from Cd_Manage every 5 frames while streaming;
// its messages call it "XAmanage".
s32 Cd_XAManage_80012110(void) {
    u8 result[8];
    s32 ret;
    s32 mode;
    s32 sector;

    ret = func_80024044(1, 0);
    mode = ret;
    switch (mode) {
    case 2:
        if (D_800E3950_cd.wait == 0) {
            if (D_800E3950_cd.ticks % 10 != 0) {
                if (func_800240AC(0x11, 0, result) != 0) {
                    sector = func_80025D84(&result[5]);
                    D_800E3950_cd.xaSector = sector;
                    if (D_800A8610_xaTracks[D_800E3950_cd.xaTrack].length < sector - D_800A8610_xaTracks[D_800E3950_cd.xaTrack].start) {
                        if (D_800A8610_xaTracks[D_800E3950_cd.xaTrack].flags & 2) {
                            Cd_PlayXA_80011F6C(D_800E3950_cd.xaTrack);
                        }
                        D_800E3950_cd.state = 0x50000;
                    }
                } else {
                    func_800A3800(D_800A41C0_strGetLocPError);
                }
            } else {
                func_800240AC(1, 0, result);
                if (result[0] & 5) {
                    func_800A3800(D_800A41D8_strXaManageResult, result[0]);
                }
            }
        } else {
            D_800E3950_cd.wait--;
        }
        break;
    case 0:
        func_800A3800(D_800A41F0_strXaManageNoIntr);
        break;
    case 5:
        func_800240AC(1, 0, result);
        func_800A3800(D_800A4204_strCdDiskErrorStatus, result[0]);
        if (D_800E3950_cd.state & 0x10000) {
            D_800E3950_cd.state = 0xF0000;
            if (D_800A8610_xaTracks[D_800E3950_cd.xaTrack].flags & 2) {
                Cd_PlayXA_80011F6C(D_800E3950_cd.xaTrack);
            }
        }
        break;
    }
    return 0;
}
