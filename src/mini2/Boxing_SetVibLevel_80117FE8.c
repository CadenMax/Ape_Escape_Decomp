#include "ctx.h"

typedef struct Pad22 {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 pad[0x1E];
} Pad22;

typedef struct Msg {
    u8 b0;
    u8 b1;
} Msg;

extern s16 D_800BCF38[2];
extern s16 D_800BCF28[2];
extern Pad22 D_8016A3A0[];
extern s16 D_800BCF1C[2];
extern Msg D_8012EE60[];
extern u8 D_8014B7A0[][0x7400];
extern s32 D_800BCE00;
extern u8 *D_800BCE8C;
extern u8 *D_800BCE90;
extern u16 D_800BCE04;
extern s16 D_800BCF46;
extern u8 *D_800BCE4C;
extern u16 D_800BCDFC;
extern u16 D_800BCE16;
extern u8 D_80146380[];

extern void Boxing_DrawScene_801027E0(s32, s32);
extern void Boxing_DrawHud_80103A20(s32);
extern void func_80104D08(s32);
extern void Boxing_StepAnimScript_8010A02C(void *);
extern void Boxing_DrawParticles_8010C420(s32);
extern void Boxing_LoadFile_801112FC(void *, void *);
extern void Boxing_BeginFrame_801135E8(s32);
extern void func_80119B08(u8 *, s32);
extern void func_8011C408(u8 *, u8 *, u8 *);
extern void Boxing_ApplySoundMode_8011218C(void);
extern void Boxing_UpdateFight_80114818(void);
extern void Boxing_CameraOrbit_8010BC14(void);
extern void Boxing_UpdateParticles_80110394(void);
extern void Boxing_UpdateVibration_80113188(void);
extern void Boxing_UpdateCrowdNoise_8010D8FC(void);

void Boxing_SetVibLevel_80117FE8(s16 i, s16 v) {
    D_800BCF38[i] = v;
}

s32 func_80118000(s32 i) {
    i &= 1;
    if (D_800BCF28[i] != 2) {
        return 0;
    }
    return ~((D_8016A3A0[i].b2 << 8) | D_8016A3A0[i].b3);
}

void func_80118050(s16 n) {
    for (; n != 0; n--) {
        Boxing_BeginFrame_801135E8(0);
    }
}

void func_80118094(s16 i, s16 v) {
    if (D_800BCF1C[i] != v) {
        D_800BCF1C[i] = v;
        D_8012EE60[0].b0 = 0;
        D_8012EE60[0].b1 = v;
        Boxing_LoadFile_801112FC(D_8012EE60, D_8014B7A0[i]);
    }
}

void func_8011810C(void) {
    Boxing_ApplySoundMode_8011218C();
}

void func_8011812C(void) {
    D_800BCE00 = 0x10003;
}

s32 func_80118140(void) {
    Boxing_BeginFrame_801135E8(1);
    func_80119B08(D_800BCE8C, 0x400);
    func_80119B08(D_800BCE90, 0x400);
    D_800BCE04 &= 0xDFFF;
    Boxing_UpdateFight_80114818();
    Boxing_CameraOrbit_8010BC14();
    Boxing_DrawScene_801027E0(D_800BCF46, 2);
    Boxing_DrawParticles_8010C420(D_800BCF46);
    func_80104D08(D_800BCF46);
    func_8011C408(D_800BCE4C + 0x10, D_800BCE8C, D_800BCE8C + 0xBFC);
    return 0;
}

s32 func_801181D0(void) {
    Boxing_BeginFrame_801135E8(1);
    func_80119B08(D_800BCE8C, 0x400);
    func_80119B08(D_800BCE90, 0x400);
    {
        u16 f = D_800BCE04;
        u16 a = D_800BCDFC;
        u16 b = D_800BCE16;
        f &= 0xDFFF;
        D_800BCE04 = f;
        D_800BCDFC = a + 1;
        D_800BCE16 = b + 1;
        D_800BCE04 = f & 0xDFDF;
    }
    Boxing_StepAnimScript_8010A02C(D_80146380);
    Boxing_UpdateParticles_80110394();
    Boxing_UpdateVibration_80113188();
    Boxing_UpdateCrowdNoise_8010D8FC();
    Boxing_CameraOrbit_8010BC14();
    Boxing_DrawScene_801027E0(1, 4);
    func_80104D08(1);
    Boxing_DrawHud_80103A20(1);
    func_8011C408(D_800BCE4C + 0x10, D_800BCE8C, D_800BCE8C + 0xBFC);
    return 0;
}
