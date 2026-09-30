#include "ctx.h"

typedef struct {
    s32 unk0;
    u8  pad4[0x28];
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    u8  pad38[8];
    u16 unk40;
} Struct12110;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8  unk8;
    u8  unk9;
    u8  unkA;
    u8  unkB;
} Struct8610;

extern Struct12110 D_800E3950_cd;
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
        if (D_800E3950_cd.unk34 == 0) {
            if (D_800E3950_cd.unk2C % 10 != 0) {
                if (func_800240AC(0x11, 0, result) != 0) {
                    sector = func_80025D84(&result[5]);
                    D_800E3950_cd.unk30 = sector;
                    if (D_800A8610_xaTracks[D_800E3950_cd.unk40].unk4 < sector - D_800A8610_xaTracks[D_800E3950_cd.unk40].unk0) {
                        if (D_800A8610_xaTracks[D_800E3950_cd.unk40].unkA & 2) {
                            Cd_PlayXA_80011F6C(D_800E3950_cd.unk40);
                        }
                        D_800E3950_cd.unk0 = 0x50000;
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
            D_800E3950_cd.unk34--;
        }
        break;
    case 0:
        func_800A3800(D_800A41F0_strXaManageNoIntr);
        break;
    case 5:
        func_800240AC(1, 0, result);
        func_800A3800(D_800A4204_strCdDiskErrorStatus, result[0]);
        if (D_800E3950_cd.unk0 & 0x10000) {
            D_800E3950_cd.unk0 = 0xF0000;
            if (D_800A8610_xaTracks[D_800E3950_cd.unk40].unkA & 2) {
                Cd_PlayXA_80011F6C(D_800E3950_cd.unk40);
            }
        }
        break;
    }
    return 0;
}
