#include "ctx.h"
#include "boxer.h"

typedef struct Mode {
    u32 w[3];
} Mode;

typedef struct Spr {
    u8 pad0[0xC];
    u16 uv0;                            // SPRT u0/v0 halfword
    u16 clut;                           // SPRT clut
    u8 pad10[4];
} Spr;

typedef struct Ent {
    u8 pad[0x40];
} Ent;

typedef struct Buf {
    u8 a[0x1000];
    u8 b[0x1000];
} Buf;

typedef struct Txt {
    s16 unk0;
    s16 var1;                           // first variable slot of the text record: DrawText code FF41 prints start[1]; here the KO-count digit in D_8012F0F0_championRecordText ("5W 0L nKO")
    u8 pad4[0x14];
} Txt;

extern u16 D_80135EA0_textures[];
extern Spr D_8012EFDC_championSprites[];
extern Ent D_801473D0_hudOts[];
extern Buf D_801477A0_ots[];
extern u8 *D_80135D50_hudOt;
extern u8 *D_80135D90_curOt;
extern u8 *D_80135D94_curOt2;
extern s16 D_80135D98_bufIdx;
extern u16 D_80135D1A_sceneTimer;
extern u16 D_80135D00_frameCount;
extern s32 D_80135D20_padHeld;
extern s16 D_80135E4A_notPaused;
extern u16 D_80135D08_gameFlags;
extern u32 D_80135D8C_padPressed;
extern Boxer D_80146380_boxers[];
extern u8 D_8012F02C_championEndingScript[];
extern Txt D_8012F0D8_championText;
extern Txt D_8012F0F0_championRecordText;

extern void Boxing_InitCrowdNoise_80110490(void);
extern void Boxing_InitConfetti_801042F8(void);
extern void func_8011C468(void *, s32, s32, s32, s32);
extern void func_80119B08(void *, s32);
extern void func_801196E4(s32);
extern void func_801209D8(s32);
extern void func_8011964C(s32);
extern void Boxing_StartAnimScript_8010A3CC(Boxer *, void *);
extern void Boxing_StartCameraOrbit_80110364(s32);
extern s32 Boxing_NameplateWidth_80104D10(s32);
extern void func_8011C3C8(void *, void *);
extern void Boxing_PrintText_80104BA4(Txt *);
extern void Boxing_DrawNameplate_80103F14(void *, s32, s32, s32);
extern void Boxing_BeginFrame_801135E8(s32);
extern void Boxing_StepAnimScript_8010A02C(Boxer *);
extern void Boxing_UpdateParticles_80110394(void);
extern void Boxing_UpdateVibration_80113188(void);
extern void Boxing_UpdateCrowdNoise_8010D8FC(void);
extern void Boxing_CameraOrbit_8010BC14(void);
extern void Boxing_DrawScene_801027E0(s32, s32);
extern void func_80104D08(s32);
extern void Boxing_DrawHud_80103A20(s32);
extern void func_8011C408(u8 *, u8 *, u8 *);
extern void Boxing_SetCrowdFade_8011057C(s32);
extern void Boxing_StopCrowdNoise_801104EC(void);
extern void Boxing_StopAllSE_8011216C(void);

void Boxing_ChampionEnding_801164FC(s16 digit) {
    Mode buf[4];
    s16 i;
    s16 j;
    s16 x;

    Boxing_InitCrowdNoise_80110490();
    Boxing_InitConfetti_801042F8();
    for (i = 0; i < 4; i++) {
        (&D_8012EFDC_championSprites[0].uv0)[i * 10] = D_80135EA0_textures[172];
        D_8012EFDC_championSprites[i].clut = D_80135EA0_textures[169];
        func_8011C468(&buf[i], 0, 0, (s16)D_80135EA0_textures[168] + (i & 1), 0);
    }
    for (j = 0; j < 2; j++) {
        func_80119B08(&D_801473D0_hudOts[j], 0x10);
        func_80119B08(D_801477A0_ots[j].a, 0x400);
        func_80119B08(D_801477A0_ots[j].b, 0x400);
    }
    D_80135D50_hudOt = (u8 *)D_801473D0_hudOts;
    D_80135D90_curOt = D_801477A0_ots[0].a;
    D_80135D94_curOt2 = D_801477A0_ots[0].b;
    D_80135D98_bufIdx = 0;
    D_80135D1A_sceneTimer = 0;
    D_80135D00_frameCount = 0;
    D_80135D20_padHeld = -1;
    func_801196E4(0);
    func_801209D8(0);
    func_8011964C(1);
    Boxing_StartAnimScript_8010A3CC(&D_80146380_boxers[0], D_8012F02C_championEndingScript);
    D_80135E4A_notPaused = 1;
    Boxing_StartCameraOrbit_80110364(0x80);
    x = 0xA0 - Boxing_NameplateWidth_80104D10(D_80146380_boxers[0].id) / 2;
    D_8012F0F0_championRecordText.var1 = digit + 0x30;
    for (j = 0; j < 0x5DC; j++) {
        func_8011C3C8(D_80135D50_hudOt + 0x38, &D_8012EFDC_championSprites[D_80135D98_bufIdx * 2 + 1]);
        func_8011C3C8(D_80135D50_hudOt + 0x38, &buf[D_80135D98_bufIdx * 2 + 1]);
        func_8011C3C8(D_80135D50_hudOt + 0x38, &D_8012EFDC_championSprites[D_80135D98_bufIdx * 2]);
        func_8011C3C8(D_80135D50_hudOt + 0x38, &buf[D_80135D98_bufIdx * 2]);
        Boxing_PrintText_80104BA4(&D_8012F0D8_championText);
        Boxing_PrintText_80104BA4(&D_8012F0F0_championRecordText);
        Boxing_DrawNameplate_80103F14(D_80135D50_hudOt + 0x38, x, 0x70, D_80146380_boxers[0].id);
        Boxing_BeginFrame_801135E8(1);
        func_80119B08(D_80135D90_curOt, 0x400);
        func_80119B08(D_80135D94_curOt2, 0x400);
        {
            u16 f = D_80135D08_gameFlags;
            u16 a = D_80135D00_frameCount;
            u16 b = D_80135D1A_sceneTimer;
            f &= 0xDFFF;
            D_80135D08_gameFlags = f;
            D_80135D00_frameCount = a + 1;
            D_80135D1A_sceneTimer = b + 1;
            D_80135D08_gameFlags = f & 0xDFDF;
        }
        Boxing_StepAnimScript_8010A02C(&D_80146380_boxers[0]);
        Boxing_UpdateParticles_80110394();
        Boxing_UpdateVibration_80113188();
        Boxing_UpdateCrowdNoise_8010D8FC();
        Boxing_CameraOrbit_8010BC14();
        Boxing_DrawScene_801027E0(1, 4);
        func_80104D08(1);
        Boxing_DrawHud_80103A20(1);
        func_8011C408(D_80135D50_hudOt + 0x10, D_80135D90_curOt, D_80135D90_curOt + 0xBFC);
        if (j == 0x514) {
            Boxing_SetCrowdFade_8011057C(-4);
        }
        if (D_80135D8C_padPressed & 0x800) {
            break;
        }
    }
    func_801196E4(0);
    Boxing_StopCrowdNoise_801104EC();
    Boxing_StopAllSE_8011216C();
    func_801209D8(0);
}
