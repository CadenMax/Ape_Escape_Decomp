#include "ctx.h"

typedef struct {
    u8 b[16];
} E16;

typedef struct {
    u8 b[64];
} E64;

typedef struct {
    u8 a[12];
    u8 b[12];
} Pair;

extern s16 D_800BCE06_playerFlags;
extern u16 D_800BCE04_gameFlags;
extern u8 *D_800BCE8C_curOt;
extern u8 *D_800BCE90_curOt2;
extern u8 *D_800BCE4C_hudOt;
extern s16 D_800BCF46_notPaused;
extern s16 D_800BCE94_bufIdx;
extern E16 D_8012ED0C_splitDividers[];
extern E64 D_8016A3E8_drawEnvPrims[];
extern Pair D_8016A588_splitDrawOffsets[];
extern Pair D_8016A4A0_splitDrawAreas[];
extern void Boxing_BeginFrame_801135E8(s32);
extern void func_80119B08(u8 *, s32);
extern void Boxing_UpdateFight_80114818(void);
extern void Boxing_CameraFight_8010BE34(void);
extern void Boxing_DrawScene_801027E0(s32, s32);
extern void Boxing_DrawParticles_8010C420(s32);
extern void func_80104D08(s32);
extern void Boxing_DrawHud_80103A20(s32);
extern void Boxing_DrawTrainingHud_8010EAFC(s32);
extern void func_8011C3C8(u8 *, void *);
extern void func_8011C408(u8 *, u8 *, u8 *);

s32 Boxing_FightFrame_8011493C(void) {
    u8 *p;

    Boxing_BeginFrame_801135E8(1);
    func_80119B08(D_800BCE8C_curOt, 0x400);
    func_80119B08(D_800BCE90_curOt2, 0x400);
    if (D_800BCE06_playerFlags & 0x8000) {
        D_800BCE04_gameFlags |= 0x2000;
    } else {
        D_800BCE04_gameFlags &= 0xDFFF;
    }
    Boxing_UpdateFight_80114818();
    Boxing_CameraFight_8010BE34();
    Boxing_DrawScene_801027E0(D_800BCF46_notPaused, 0);
    Boxing_DrawParticles_8010C420(D_800BCF46_notPaused);
    func_80104D08(D_800BCF46_notPaused);
    Boxing_DrawHud_80103A20(D_800BCF46_notPaused);
    if (D_800BCE04_gameFlags & 0x10) {
        Boxing_DrawTrainingHud_8010EAFC(D_800BCF46_notPaused);
    }
    if (!(D_800BCE04_gameFlags & 0x2000)) {
        func_8011C408(D_800BCE4C_hudOt + 0x10, D_800BCE8C_curOt, D_800BCE8C_curOt + 0xFFC);
    } else {
        p = D_800BCE4C_hudOt + 0x10;
        func_8011C3C8(p, &D_8012ED0C_splitDividers[D_800BCE94_bufIdx]);
        func_8011C3C8(p, &D_8016A3E8_drawEnvPrims[D_800BCE94_bufIdx]);
        func_8011C408(p, D_800BCE90_curOt2, D_800BCE90_curOt2 + 0xFFC);
        func_8011C3C8(p, D_8016A588_splitDrawOffsets[D_800BCE94_bufIdx].b);
        func_8011C3C8(p, D_8016A4A0_splitDrawAreas[D_800BCE94_bufIdx].b);
        func_8011C408(p, D_800BCE8C_curOt, D_800BCE8C_curOt + 0xFFC);
        func_8011C3C8(p, D_8016A588_splitDrawOffsets[D_800BCE94_bufIdx].a);
        func_8011C3C8(p, D_8016A4A0_splitDrawAreas[D_800BCE94_bufIdx].a);
    }
    return 0;
}
