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

extern u16 D_800BCE04;
extern u8 *D_800BCE8C;
extern u8 *D_800BCE90;
extern u8 *D_800BCE4C;
extern s16 D_800BCF46;
extern s16 D_800BCE94;
extern E16 D_8012ED0C[];
extern E64 D_8016A3E8[];
extern Pair D_8016A588[];
extern Pair D_8016A4A0[];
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
    func_80119B08(D_800BCE8C, 0x400);
    func_80119B08(D_800BCE90, 0x400);
    D_800BCE04 |= 0x2000;
    Boxing_UpdateFight_80114818();
    Boxing_CameraSweep_8010BD58();
    Boxing_DrawScene_801027E0(D_800BCF46, 1);
    func_80104D08(D_800BCF46);
    Boxing_DrawHud_80103A20(D_800BCF46);
    p = D_800BCE4C + 0x10;
    func_8011C3C8(p, &D_8012ED0C[D_800BCE94]);
    func_8011C3C8(p, &D_8016A3E8[D_800BCE94]);
    func_8011C408(p, D_800BCE90, D_800BCE90 + 0xFFC);
    func_8011C3C8(p, D_8016A588[D_800BCE94].b);
    func_8011C3C8(p, D_8016A4A0[D_800BCE94].b);
    func_8011C408(p, D_800BCE8C, D_800BCE8C + 0xFFC);
    func_8011C3C8(p, D_8016A588[D_800BCE94].a);
    func_8011C3C8(p, D_8016A4A0[D_800BCE94].a);
    return 0;
}
