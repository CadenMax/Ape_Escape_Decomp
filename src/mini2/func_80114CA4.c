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
extern s16 D_800BCDFC;
extern s16 D_800BCE16;
extern s16 D_800BCE94;
extern E16 D_8012ED0C[];
extern E64 D_8016A3E8[];
extern Pair D_8016A588[];
extern Pair D_8016A4A0[];
extern void func_801135E8(s32);
extern void func_80119B08(u8 *, s32);
extern void func_8010A4E8(void);
extern void func_80110394(void);
extern void func_80113188(void);
extern void func_8010D8FC(void);
extern void func_8010BD58(void);
extern void func_801027E0(s32, s32);
extern void func_80104D08(s32);
extern void func_80103A20(s32);
extern void func_8011C3C8(u8 *, void *);
extern void func_8011C408(u8 *, u8 *, u8 *);

s32 func_80114CA4(void) {
    u8 *p;

    func_801135E8(1);
    func_80119B08(D_800BCE8C, 0x400);
    func_80119B08(D_800BCE90, 0x400);
    D_800BCE04 |= 0x2000;
    D_800BCDFC++;
    D_800BCE16++;
    D_800BCE04 &= 0xFFDF;
    func_8010A4E8();
    func_80110394();
    func_80113188();
    func_8010D8FC();
    func_8010BD58();
    func_801027E0(1, 3);
    func_80104D08(1);
    func_80103A20(1);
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
