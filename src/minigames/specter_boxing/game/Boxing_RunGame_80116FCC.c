// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Boxing_RunDemo_80116B00
#define DECLARES_Boxing_RunMatch_801158F8
#include "ctx.h"
#include "boxer.h"
#include "mini2_inline.h"

// Declared as taking 1 argument (the definition takes none): the shipped code in this file needs it.
s16 Boxing_RunDemo_80116B00(s16);

// Declared as taking 1 argument (the definition takes none): the shipped code in this file needs it.
s16 Boxing_RunMatch_801158F8(s16);

extern Boxer D_80146380_boxers[];
extern s16 D_80135E20_loadedModel[2];
// D_8012EE60_bxsaruPackEntry: "..BXSARU.BIN;1", a Boxing_LoadFile_801112FC name: a leading 0 marks an entry of the pack file named
// from +2, and [1] is the entry's index
extern char D_8012EE60_bxsaruPackEntry[];
extern u8 D_8014B7A0_boxerModelBufs[][0x7400];
extern u8 D_80159FA0_boxerModelCopies[][0x7400];
extern s16 D_80135D0A_playerFlags;
extern u16 D_80135D08_gameFlags;
extern s16 D_80135E38_vibSmallTimer[2];
extern s16 D_80135E40_vibLargeTimer[2];
extern s16 D_80135E3C_vibLevel[2];
extern u32 D_801473D0_hudOts[][0x10];
extern u32 D_801477A0_ots[][2][0x400];
extern u32 *D_80135D90_curOt;
extern u32 *D_80135D94_curOt2;
extern s16 D_80135D98_bufIdx;
extern s16 D_80135D1A_sceneTimer;
extern s16 D_80135D00_frameCount;
extern void (*D_80135E18_frameFunc)(void);
extern u16 D_8012ED68_vsRetryMenu[];
extern u16 D_8012ED5C_trainingRetryMenu[];
extern void bcopy(u8 *, u8 *, s32);
extern void Boxing_ClearScreen_801119F4(void);
extern void SetDispMask(s32);
extern void Boxing_SeedRand_80111D28(void);
extern void Boxing_ResetCamera_80110324(void);
extern void Boxing_InitBoxers_801053FC(void);
extern void Boxing_InitTrainingHud_8010E0B4(void);
extern void Boxing_ClearParticles_801101FC(void);
extern void Boxing_EmptyStub_80104CF8(void);
extern void Boxing_EmptyStub_80104D00(void);
extern void Boxing_HideBanner_801049F8(void);
extern void Boxing_InitCrowdNoise_80110490(void);
extern void ClearOTag(u32 *, s32);
extern s16 Boxing_RunTraining_80116D74(void);
extern void Boxing_StopCrowdNoise_801104EC(void);
extern void DrawSync(s32);
extern void VSync(s32);

s16 Boxing_RunGame_80116FCC(s16 arg) {
    s16 i;
    s16 k;
    s16 j;
    s16 ret;

    if (arg & 0x800) {
        D_80146380_boxers[1].id = 0x14;
    } else if (D_80146380_boxers[1].id >= 0x14) {
        D_80146380_boxers[1].id = 1;
    }

    for (i = 0; i < 2; i++) {
        if (D_80146380_boxers[i].id >= 0x14) {
            k = 0x28;
        } else {
            k = i + D_80146380_boxers[i].id * 2;
        }

        if (D_80135E20_loadedModel[i] != k) {
            D_80135E20_loadedModel[i] = k;
            D_8012EE60_bxsaruPackEntry[0] = 0;
            D_8012EE60_bxsaruPackEntry[1] = k;
            Boxing_LoadFile_801112FC(D_8012EE60_bxsaruPackEntry, D_8014B7A0_boxerModelBufs[i]);
        }

        bcopy(D_8014B7A0_boxerModelBufs[i], D_80159FA0_boxerModelCopies[i], 0x7400);
    }

    switch (arg & 0x3800) {
    default:
        D_80135D0A_playerFlags = 0x5000;
        D_80135D08_gameFlags = 0x200;
        break;
    case 0x1000:
        D_80135D0A_playerFlags = -0x1000;
        D_80135D08_gameFlags = 0x1200;
        break;
    case 0x2000:
        D_80135D0A_playerFlags = 0;
        D_80135D08_gameFlags = 0;
        break;
    case 0x3000:
        D_80135D0A_playerFlags = 0;
        D_80135D08_gameFlags = 0x1000;
        break;
    case 0x800:
        D_80135D0A_playerFlags = 0x5000;
        D_80135D08_gameFlags = 0x210;
        break;
    }

    Boxing_ClearScreen_801119F4();
    SetDispMask(1);
    Boxing_SeedRand_80111D28();

    for (i = D_80146380_boxers[0].id + D_80146380_boxers[1].id; i != 0; i--) {
        Boxing_Rand_80111D38();
    }

    Boxing_ResetCamera_80110324();
    Boxing_InitBoxers_801053FC();
    Boxing_InitTrainingHud_8010E0B4();
    Boxing_ClearParticles_801101FC();

    for (j = 0; j < 2; j++) {
        D_80135E38_vibSmallTimer[j] = 0;
        D_80135E40_vibLargeTimer[j] = 0;
        D_80135E3C_vibLevel[j] = 0;
    }

    Boxing_EmptyStub_80104CF8();
    Boxing_EmptyStub_80104D00();
    Boxing_HideBanner_801049F8();
    Boxing_InitCrowdNoise_80110490();

    for (i = 0; i < 2; i++) {
        ClearOTag(D_801473D0_hudOts[i], 0x10);
        ClearOTag(D_801477A0_ots[i][0], 0x400);
        ClearOTag(D_801477A0_ots[i][1], 0x400);
    }

    D_80135D50_hudOt = D_801473D0_hudOts[0];
    D_80135D90_curOt = D_801477A0_ots[0][0];
    D_80135D94_curOt2 = D_801477A0_ots[0][1];
    D_80135D98_bufIdx = 0;
    D_80135D1A_sceneTimer = 0;
    D_80135D00_frameCount = 0;
    D_80135D08_gameFlags &= 0x1210;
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

        D_80135E36_menuTimer = 0;
        D_80135E34_menuCursor = 0;

        do {
            D_80135E18_frameFunc();
        } while (menu_step(D_8012ED68_vsRetryMenu, 1) == 0);

        if (D_80135E34_menuCursor == 0) {
            ret = -2;
        }
        break;
    case 0x800:
        if (Boxing_RunTraining_80116D74() != 0) {
            ret = -1;
            break;
        }

        D_80135E36_menuTimer = 0;
        D_80135E34_menuCursor = 0;

        do {
            Boxing_FightFrame_8011493C();
        } while (menu_step(D_8012ED5C_trainingRetryMenu, 1) == 0);

        if (D_80135E34_menuCursor == 0) {
            ret = -2;
        }
        break;
    case 0x2000:
    case 0x3000:
        ret = Boxing_RunDemo_80116B00(arg);
        break;
    }

    Boxing_StopCrowdNoise_801104EC();
    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    return ret;
}
