// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_SetDrawMode
#include "ctx.h"
#include "boxer.h"
#include "boxing.h"
#include "padbuttons.h"
#include "libetc.h"

// Declared as taking p as void * and tw as s32 (Sony's declaration in libgpu.h: void SetDrawMode(DR_MODE *p, int dfe,
// int dtd, int tpage, RECT *tw)): the shipped code in this file needs it.
extern void SetDrawMode(void *, s32, s32, s32, s32);

typedef struct Mode {
    u32 w[3];
} Mode;

typedef struct Spr {
    u8 pad0[0xC];
    u16 uv0;                            // SPRT u0/v0 halfword
    u16 clut;                           // SPRT clut
    u8 pad10[4];
} Spr;

typedef struct Txt {
    s16 unk0;
    s16 var1;                           // first variable slot of the text record: DrawText code FF41 prints start[1]; here the KO-count digit in D_8012F0F0_championRecordText ("5W 0L nKO")
    u8 pad4[0x14];
} Txt;

// The same record layout, 6 bytes longer: D_8012F0F0_championRecordText runs to its 0xFFFF end.
typedef struct RecordTxt {
    s16 unk0;
    s16 var1;                           // the KO-count digit (FF41 prints it)
    u8 pad4[0x1A];
} RecordTxt;

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
// Two sprites per draw buffer ([bufIdx * 2] and [bufIdx * 2 + 1]); uv0 and clut are set at run time.
Spr D_8012EFDC_championSprites[4] = {
    { { 0, 0, 0, 4, 128, 128, 128, 101, 14, 0, 16, 0 }, 0, 0, { 0, 1, 36, 0 } },
    { { 0, 0, 0, 4, 128, 128, 128, 101, 14, 1, 16, 0 }, 0, 0, { 36, 0, 36, 0 } },
    { { 0, 0, 0, 4, 128, 128, 128, 101, 14, 0, 16, 0 }, 0, 0, { 0, 1, 36, 0 } },
    { { 0, 0, 0, 4, 128, 128, 128, 101, 14, 1, 16, 0 }, 0, 0, { 36, 0, 36, 0 } },
};
// An anim script (ends at its 0xFFFD loop command; the zero after it is padding).
u16 D_8012F02C_championEndingScript[] = { 15, 0, 0, 0, 0, 0x8001, 11, 48, 12, 48, 0xFFFD };
Txt D_8012F0D8_championText = {
    -256, 32, { 92, 0, 67, 0, 104, 0, 97, 0, 109, 0, 112, 0, 105, 0, 111, 0, 110, 0, 255, 255 },
};
RecordTxt D_8012F0F0_championRecordText = {
    -175, 0, { 0, 255, 160, 128, 164, 0, 53, 0, 87, 0, 32, 0, 48, 0, 76, 0, 32, 0, 65, 255, 75, 0, 79, 0, 255, 255 },
};

void Boxing_ChampionEnding_801164FC(s16 digit) {
    Mode buf[4];
    s16 i;
    s16 j;
    s16 x;

    Boxing_InitCrowdNoise_80110490();
    Boxing_InitConfetti_801042F8();

    for (i = 0; i < 4; i++) {
        (&D_8012EFDC_championSprites[0].uv0)[i * 10] = D_80135EA0_textures[21].uv0;
        D_8012EFDC_championSprites[i].clut = D_80135EA0_textures[21].clut;
        SetDrawMode(&buf[i], 0, 0, D_80135EA0_textures[21].tpage + (i & 1), 0);
    }

    for (j = 0; j < 2; j++) {
        ClearOTag(D_801473D0_hudOts[j], 0x10);
        ClearOTag(D_801477A0_ots[j][0], 0x400);
        ClearOTag(D_801477A0_ots[j][1], 0x400);
    }

    D_80135D50_hudOt = D_801473D0_hudOts[0];
    D_80135D90_curOt = D_801477A0_ots[0][0];
    D_80135D94_curOt2 = D_801477A0_ots[0][1];
    D_80135D98_bufIdx = 0;
    D_80135D1A_sceneTimer = 0;
    D_80135D00_frameCount = 0;
    D_80135D20_padHeld = -1;
    DrawSync(0);
    VSync(0);
    SetDispMask(1);
    Boxing_StartAnimScript_8010A3CC(&D_80146380_boxers[0], D_8012F02C_championEndingScript);
    D_80135E4A_notPaused = 1;
    Boxing_StartCameraOrbit_80110364(0x80);
    x = 0xA0 - Boxing_NameplateWidth_80104D10(D_80146380_boxers[0].id) / 2;
    D_8012F0F0_championRecordText.var1 = digit + 0x30;

    for (j = 0; j < 0x5DC; j++) {
        AddPrim(D_80135D50_hudOt + 0xE, &D_8012EFDC_championSprites[D_80135D98_bufIdx * 2 + 1]);
        AddPrim(D_80135D50_hudOt + 0xE, &buf[D_80135D98_bufIdx * 2 + 1]);
        AddPrim(D_80135D50_hudOt + 0xE, &D_8012EFDC_championSprites[D_80135D98_bufIdx * 2]);
        AddPrim(D_80135D50_hudOt + 0xE, &buf[D_80135D98_bufIdx * 2]);
        Boxing_PrintText_80104BA4(&D_8012F0D8_championText);
        Boxing_PrintText_80104BA4(&D_8012F0F0_championRecordText);
        Boxing_DrawNameplate_80103F14(D_80135D50_hudOt + 0xE, x, 0x70, D_80146380_boxers[0].id);
        Boxing_BeginFrame_801135E8(1);
        ClearOTag(D_80135D90_curOt, 0x400);
        ClearOTag(D_80135D94_curOt2, 0x400);
        {
            u16 f = D_80135D08_gameFlags;
            u16 a = D_80135D00_frameCount;
            u16 b = D_80135D1A_sceneTimer;
            f &= ~BOXING_GAME_SPLIT_VIEW;
            D_80135D08_gameFlags = f;
            D_80135D00_frameCount = a + 1;
            D_80135D1A_sceneTimer = b + 1;
            D_80135D08_gameFlags = f & ~(BOXING_GAME_DOWN_COUNT | BOXING_GAME_SPLIT_VIEW);
        }

        Boxing_StepAnimScript_8010A02C(&D_80146380_boxers[0]);
        Boxing_UpdateParticles_80110394();
        Boxing_UpdateVibration_80113188();
        Boxing_UpdateCrowdNoise_8010D8FC();
        Boxing_CameraOrbit_8010BC14();
        Boxing_DrawScene_801027E0(1, 4);
        Boxing_EmptyStub_80104D08(1);
        Boxing_DrawHud_80103A20(1);
        AddPrims(D_80135D50_hudOt + 4, D_80135D90_curOt, D_80135D90_curOt + 0x2FF);

        if (j == 0x514) {
            Boxing_SetCrowdFade_8011057C(-4);
        }

        if (D_80135D8C_padPressed & PAD_START) {
            break;
        }
    }

    DrawSync(0);
    Boxing_StopCrowdNoise_801104EC();
    Boxing_StopAllSE_8011216C();
    VSync(0);
}
