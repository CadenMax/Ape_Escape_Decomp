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

extern Obj D_80146380[];
extern s16 D_800BCF1C[2];
extern Req D_8012EE60[];
extern Buf D_8014B7A0[];
extern Buf D_80159FA0[];
extern s16 D_800BCE06;
extern u16 D_800BCE04;
extern s16 D_800BCF34[2];
extern s16 D_800BCF3C[2];
extern s16 D_800BCF38[2];
extern u8 D_801473D0[];
extern u8 D_801477A0[];
extern u8 *D_800BCE8C;
extern u8 *D_800BCE90;
extern s16 D_800BCE94;
extern s16 D_800BCE16;
extern s16 D_800BCDFC;
extern void (*D_800BCF14)(void);
extern u16 D_8012ED68[];
extern u16 D_8012ED5C[];
extern void func_801112FC(Req *, Buf *);
extern void func_80118638(Buf *, Buf *, s32);
extern void func_801119F4(void);
extern void func_8011964C(s32);
extern void func_80111D28(void);
extern void func_80111D38(void);
extern void func_80110324(void);
extern void func_801053FC(void);
extern void func_8010E0B4(void);
extern void func_801101FC(void);
extern void func_80104CF8(void);
extern void func_80104D00(void);
extern void func_801049F8(void);
extern void func_80110490(void);
extern void func_80119B08(u8 *, s32);
extern s16 func_801158F8(s16);
extern s16 func_80116D74(void);
extern s16 func_8011493C(void);
extern s16 func_80116B00(s16);
extern void func_801104EC(void);
extern void func_801196E4(s32);
extern void func_801209D8(s32);

s16 func_80116FCC(s16 arg) {
    s16 i;
    s16 k;
    s16 j;
    s16 ret;

    if (arg & 0x800) {
        D_80146380[1].unk3A2 = 0x14;
    } else if (D_80146380[1].unk3A2 >= 0x14) {
        D_80146380[1].unk3A2 = 1;
    }
    for (i = 0; i < 2; i++) {
        if (D_80146380[i].unk3A2 >= 0x14) {
            k = 0x28;
        } else {
            k = i + D_80146380[i].unk3A2 * 2;
        }
        if (D_800BCF1C[i] != k) {
            D_800BCF1C[i] = k;
            D_8012EE60[0].b0 = 0;
            D_8012EE60[0].b1 = k;
            func_801112FC(D_8012EE60, &D_8014B7A0[i]);
        }
        func_80118638(&D_8014B7A0[i], &D_80159FA0[i], 0x7400);
    }
    switch (arg & 0x3800) {
    default:
        D_800BCE06 = 0x5000;
        D_800BCE04 = 0x200;
        break;
    case 0x1000:
        D_800BCE06 = -0x1000;
        D_800BCE04 = 0x1200;
        break;
    case 0x2000:
        D_800BCE06 = 0;
        D_800BCE04 = 0;
        break;
    case 0x3000:
        D_800BCE06 = 0;
        D_800BCE04 = 0x1000;
        break;
    case 0x800:
        D_800BCE06 = 0x5000;
        D_800BCE04 = 0x210;
        break;
    }
    func_801119F4();
    func_8011964C(1);
    func_80111D28();
    for (i = D_80146380[0].unk3A2 + D_80146380[1].unk3A2; i != 0; i--) {
        func_80111D38();
    }
    func_80110324();
    func_801053FC();
    func_8010E0B4();
    func_801101FC();
    for (j = 0; j < 2; j++) {
        D_800BCF34[j] = 0;
        D_800BCF3C[j] = 0;
        D_800BCF38[j] = 0;
    }
    func_80104CF8();
    func_80104D00();
    func_801049F8();
    func_80110490();
    for (i = 0; i < 2; i++) {
        func_80119B08(D_801473D0 + i * 64, 0x10);
        func_80119B08(D_801477A0 + i * 0x2000, 0x400);
        func_80119B08(D_801477A0 + 0x1000 + i * 0x2000, 0x400);
    }
    D_800BCE4C = D_801473D0;
    D_800BCE8C = D_801477A0;
    D_800BCE90 = D_801477A0 + 0x1000;
    D_800BCE94 = 0;
    D_800BCE16 = 0;
    D_800BCDFC = 0;
    D_800BCE04 &= 0x1210;
    ret = 0;
    switch (arg & 0x3800) {
    default:
        ret = func_801158F8(arg);
        break;
    case 0x1000:
        if (func_801158F8(arg) != 0) {
            ret = -1;
            break;
        }
        D_800BCF32 = 0;
        D_800BCF30 = 0;
        do {
            D_800BCF14();
        } while (menu_step(D_8012ED68, 1) == 0);
        if (D_800BCF30 == 0) {
            ret = -2;
        }
        break;
    case 0x800:
        if (func_80116D74() != 0) {
            ret = -1;
            break;
        }
        D_800BCF32 = 0;
        D_800BCF30 = 0;
        do {
            func_8011493C();
        } while (menu_step(D_8012ED5C, 1) == 0);
        if (D_800BCF30 == 0) {
            ret = -2;
        }
        break;
    case 0x2000:
    case 0x3000:
        ret = func_80116B00(arg);
        break;
    }
    func_801104EC();
    func_801196E4(0);
    func_801209D8(0);
    func_8011964C(0);
    return ret;
}
