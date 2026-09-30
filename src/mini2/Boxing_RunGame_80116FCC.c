#include "ctx.h"
#include "mini2_inline.h"

typedef struct {
    u8 pad0[0x3A2];
    s16 unk3A2;
    u8 pad3A4[0x828 - 0x3A4];
} Obj;

typedef struct {
    u8 b0;
    u8 b1;
} Req;

typedef struct {
    u8 b[0x7400];
} Buf;

extern Obj D_80146380_boxers[];
extern s16 D_800BCF1C_loadedModel[2];
extern Req D_8012EE60_bxsaruRecord[];
extern Buf D_8014B7A0_boxerModelBufs[];
extern Buf D_80159FA0_boxerModelCopies[];
extern s16 D_800BCE06_playerFlags;
extern u16 D_800BCE04_gameFlags;
extern s16 D_800BCF34_vibSmallTimer[2];
extern s16 D_800BCF3C_vibLargeTimer[2];
extern s16 D_800BCF38_vibLevel[2];
extern u8 D_801473D0_hudOts[];
extern u8 D_801477A0_ots[];
extern u8 *D_800BCE8C_curOt;
extern u8 *D_800BCE90_curOt2;
extern s16 D_800BCE94_bufIdx;
extern s16 D_800BCE16_sceneTimer;
extern s16 D_800BCDFC_frameCount;
extern void (*D_800BCF14_frameFunc)(void);
extern u16 D_8012ED68_vsRetryMenu[];
extern u16 D_8012ED5C_trainingRetryMenu[];
extern void Boxing_LoadFile_801112FC(Req *, Buf *);
extern void func_80118638(Buf *, Buf *, s32);
extern void Boxing_ClearScreen_801119F4(void);
extern void func_8011964C(s32);
extern void Boxing_SeedRand_80111D28(void);
extern void Boxing_Rand_80111D38(void);
extern void Boxing_ResetCamera_80110324(void);
extern void Boxing_InitBoxers_801053FC(void);
extern void Boxing_InitTrainingHud_8010E0B4(void);
extern void Boxing_ClearParticles_801101FC(void);
extern void func_80104CF8(void);
extern void func_80104D00(void);
extern void Boxing_HideBanner_801049F8(void);
extern void Boxing_InitCrowdNoise_80110490(void);
extern void func_80119B08(u8 *, s32);
extern s16 Boxing_RunMatch_801158F8(s16);
extern s16 Boxing_RunTraining_80116D74(void);
extern s16 Boxing_FightFrame_8011493C(void);
extern s16 Boxing_RunDemo_80116B00(s16);
extern void Boxing_StopCrowdNoise_801104EC(void);
extern void func_801196E4(s32);
extern void func_801209D8(s32);

s16 Boxing_RunGame_80116FCC(s16 arg) {
    s16 i;
    s16 k;
    s16 j;
    s16 ret;

    if (arg & 0x800) {
        D_80146380_boxers[1].unk3A2 = 0x14;
    } else if (D_80146380_boxers[1].unk3A2 >= 0x14) {
        D_80146380_boxers[1].unk3A2 = 1;
    }
    for (i = 0; i < 2; i++) {
        if (D_80146380_boxers[i].unk3A2 >= 0x14) {
            k = 0x28;
        } else {
            k = i + D_80146380_boxers[i].unk3A2 * 2;
        }
        if (D_800BCF1C_loadedModel[i] != k) {
            D_800BCF1C_loadedModel[i] = k;
            D_8012EE60_bxsaruRecord[0].b0 = 0;
            D_8012EE60_bxsaruRecord[0].b1 = k;
            Boxing_LoadFile_801112FC(D_8012EE60_bxsaruRecord, &D_8014B7A0_boxerModelBufs[i]);
        }
        func_80118638(&D_8014B7A0_boxerModelBufs[i], &D_80159FA0_boxerModelCopies[i], 0x7400);
    }
    switch (arg & 0x3800) {
    default:
        D_800BCE06_playerFlags = 0x5000;
        D_800BCE04_gameFlags = 0x200;
        break;
    case 0x1000:
        D_800BCE06_playerFlags = -0x1000;
        D_800BCE04_gameFlags = 0x1200;
        break;
    case 0x2000:
        D_800BCE06_playerFlags = 0;
        D_800BCE04_gameFlags = 0;
        break;
    case 0x3000:
        D_800BCE06_playerFlags = 0;
        D_800BCE04_gameFlags = 0x1000;
        break;
    case 0x800:
        D_800BCE06_playerFlags = 0x5000;
        D_800BCE04_gameFlags = 0x210;
        break;
    }
    Boxing_ClearScreen_801119F4();
    func_8011964C(1);
    Boxing_SeedRand_80111D28();
    for (i = D_80146380_boxers[0].unk3A2 + D_80146380_boxers[1].unk3A2; i != 0; i--) {
        Boxing_Rand_80111D38();
    }
    Boxing_ResetCamera_80110324();
    Boxing_InitBoxers_801053FC();
    Boxing_InitTrainingHud_8010E0B4();
    Boxing_ClearParticles_801101FC();
    for (j = 0; j < 2; j++) {
        D_800BCF34_vibSmallTimer[j] = 0;
        D_800BCF3C_vibLargeTimer[j] = 0;
        D_800BCF38_vibLevel[j] = 0;
    }
    func_80104CF8();
    func_80104D00();
    Boxing_HideBanner_801049F8();
    Boxing_InitCrowdNoise_80110490();
    for (i = 0; i < 2; i++) {
        func_80119B08(D_801473D0_hudOts + i * 64, 0x10);
        func_80119B08(D_801477A0_ots + i * 0x2000, 0x400);
        func_80119B08(D_801477A0_ots + 0x1000 + i * 0x2000, 0x400);
    }
    D_800BCE4C_hudOt = D_801473D0_hudOts;
    D_800BCE8C_curOt = D_801477A0_ots;
    D_800BCE90_curOt2 = D_801477A0_ots + 0x1000;
    D_800BCE94_bufIdx = 0;
    D_800BCE16_sceneTimer = 0;
    D_800BCDFC_frameCount = 0;
    D_800BCE04_gameFlags &= 0x1210;
    ret = 0;
    switch (arg & 0x3800) {
    default:
        ret = Boxing_RunMatch_801158F8(arg);
        break;
    case 0x1000:
        if (Boxing_RunMatch_801158F8(arg) != 0) {
            ret = -1;
            break;
        }
        D_800BCF32_menuTimer = 0;
        D_800BCF30_menuCursor = 0;
        do {
            D_800BCF14_frameFunc();
        } while (menu_step(D_8012ED68_vsRetryMenu, 1) == 0);
        if (D_800BCF30_menuCursor == 0) {
            ret = -2;
        }
        break;
    case 0x800:
        if (Boxing_RunTraining_80116D74() != 0) {
            ret = -1;
            break;
        }
        D_800BCF32_menuTimer = 0;
        D_800BCF30_menuCursor = 0;
        do {
            Boxing_FightFrame_8011493C();
        } while (menu_step(D_8012ED5C_trainingRetryMenu, 1) == 0);
        if (D_800BCF30_menuCursor == 0) {
            ret = -2;
        }
        break;
    case 0x2000:
    case 0x3000:
        ret = Boxing_RunDemo_80116B00(arg);
        break;
    }
    Boxing_StopCrowdNoise_801104EC();
    func_801196E4(0);
    func_801209D8(0);
    func_8011964C(0);
    return ret;
}
