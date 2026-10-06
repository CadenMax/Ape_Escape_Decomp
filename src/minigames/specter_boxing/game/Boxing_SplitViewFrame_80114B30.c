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

extern u16 D_80135D08_gameFlags;
extern u8 *D_80135D90_curOt;
extern u8 *D_80135D94_curOt2;
extern u8 *D_80135D50_hudOt;
extern s16 D_80135E4A_notPaused;
extern s16 D_80135D98_bufIdx;
extern E16 D_8012ED0C_splitDividers[];
extern E64 D_8016A3E8_drawEnvPrims[];
extern Pair D_8016A588_splitDrawOffsets[];
extern Pair D_8016A4A0_splitDrawAreas[];
extern void Boxing_BeginFrame_801135E8(s32);
extern void func_80119B08(u8 *, s32);
extern void Boxing_UpdateFight_80114818(void);
extern void Boxing_CameraSweep_8010BD58(void);
extern void Boxing_DrawScene_801027E0(s32, s32);
extern void func_80104D08(s32);
extern void Boxing_DrawHud_80103A20(s32);
extern void func_8011C3C8(u8 *, void *);
extern void func_8011C408(u8 *, u8 *, u8 *);

s32 Boxing_SplitViewFrame_80114B30(void) {
    u8 *p;

    Boxing_BeginFrame_801135E8(1);
    func_80119B08(D_80135D90_curOt, 0x400);
    func_80119B08(D_80135D94_curOt2, 0x400);
    D_80135D08_gameFlags |= 0x2000;
    Boxing_UpdateFight_80114818();
    Boxing_CameraSweep_8010BD58();
    Boxing_DrawScene_801027E0(D_80135E4A_notPaused, 1);
    func_80104D08(D_80135E4A_notPaused);
    Boxing_DrawHud_80103A20(D_80135E4A_notPaused);
    p = D_80135D50_hudOt + 0x10;
    func_8011C3C8(p, &D_8012ED0C_splitDividers[D_80135D98_bufIdx]);
    func_8011C3C8(p, &D_8016A3E8_drawEnvPrims[D_80135D98_bufIdx]);
    func_8011C408(p, D_80135D94_curOt2, D_80135D94_curOt2 + 0xFFC);
    func_8011C3C8(p, D_8016A588_splitDrawOffsets[D_80135D98_bufIdx].b);
    func_8011C3C8(p, D_8016A4A0_splitDrawAreas[D_80135D98_bufIdx].b);
    func_8011C408(p, D_80135D90_curOt, D_80135D90_curOt + 0xFFC);
    func_8011C3C8(p, D_8016A588_splitDrawOffsets[D_80135D98_bufIdx].a);
    func_8011C3C8(p, D_8016A4A0_splitDrawAreas[D_80135D98_bufIdx].a);
    return 0;
}
