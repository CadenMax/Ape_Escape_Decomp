// boxing.h: MINI2.EXE's game (src/minigames/specter_boxing): the objects its functions share, besides the boxers
// (include/boxer.h) and the packet cursor (include/mini2_sprt.h). Keep this header C89 and GCC
// 2.7.2-clean, like ctx.h.
#ifndef BOXING_H
#define BOXING_H

#include "libgpu.h"

#include "boxer.h"
#include "minigame_pad.h"
#include "pad.h"

// Types other files define, for the prototypes below.
struct Block;
struct CdPath;
struct Panic;

// A texture of D_80135EA0_textures: its TIM's tpage and CLUT, the image size, and the u / v of a quad's four corners on
// it.
typedef struct Tex {
    s16 tpage;                  // tpage (TIM tpage | D_8012ECA4_texTpageBits[i]); passed to SetDrawMode
    u16 clut;                   // clut id of the TIM (D_80135D58_timClut)
    s16 imageW;                 // TIM image width in VRAM units (D_80135D66_timImageW)
    u16 imageH;                 // TIM image height (D_80135D5A_timImageH)
    u16 uv0;                    // u | v << 8 of the image corner (D_80135D7C_timUv0)
    u16 uv1;                    // u | v << 8 of the other three corners of a quad on the image
    u16 uv2;                    //   (Boxing_DrawParticle_8010C1C8 copies uv0 .. uv3 into its POLY_FT4)
    u16 uv3;
} Tex;

// A number shown on the training HUD (Boxing_InitNumber_8010DC20 sets it up): its value, its four decimal digits,
// and one 12x16 digit sprite per digit slot and buffer.
typedef struct BoxingNumber {
    s16 val;                // 0x00 the value
    u8 d[4];                // 0x02 its digits, thousands first (D_80135C34_digitDivisors)
    SPRT spr[2][8];         // 0x08 per buffer, one per digit slot
} BoxingNumber;

// A particle (D_80168970_particles[8], 0x28 bytes): hit sparks and light impacts (Boxing_SpawnHitSparks_8010C88C,
// Boxing_SpawnLightImpactParticles_8010C554), moved by Boxing_UpdateParticles_80110394 and drawn as billboards by
// Boxing_DrawParticle_8010C1C8.
typedef struct BoxingParticle {
    SVECTOR pos;            // 0x00 position (px, py, pz >> 8)
    SVECTOR vel;            // 0x08 velocity, added to px, py, pz each frame
    s32 px;                 // 0x10 x << 8 (sub-unit position)
    s32 py;                 // 0x14 y << 8
    s32 pz;                 // 0x18 z << 8
    s32 unk1C;              // 0x1C no access in retail or the 1999 prototype
    u8 type;                // 0x20 particle type: indexes D_8012CEC4_particleLife and D_8012CED4_particleTex; type 3 grows
                            //      instead of shrinking
    u8 life;                // 0x21 frames left, from D_8012CEC4_particleLife[type]; 0 = free slot; brightness =
                            //      life * 16 + 0x20, capped at 0x80
    u8 size;                // 0x22 base size (spawn argument); drawn size = (scale * size >> 4 << 11) / (screen z / 4),
                            //      capped at 0x60
    u8 scale;               // 0x23 size multiplier: life + 1, or 4 - life for type 3
    Tex *tex;               // 0x24 D_80135EA0_textures entry for the type
} BoxingParticle;

// A confetti piece of the champion ending (D_80146100_confetti[0x50]; Boxing_InitConfetti_801042F8 scatters them,
// Boxing_DrawConfetti_80104434 drops and spins them).
typedef struct BoxingConfetti {
    s16 x;                  // 0x0 position
    s16 y;                  // 0x2 +2 per frame, kept negative (| 0xFE00)
    s16 z;                  // 0x4
    u16 spin;               // 0x6 +1 per frame; the low 5 bits pick one of the 32 BoxingConfettiShapes
} BoxingConfetti;

// A confetti triangle at one of 32 rotations (D_80147470_confettiShapes[0x20], Boxing_InitConfetti_801042F8).
typedef struct BoxingConfettiShape {
    SVECTOR v[3];           // 0x0
} BoxingConfettiShape;

// A place of the championship ladder (D_80147770_ladder; Boxing_BuildLadder_80117648 fills it, Boxing_LadderScreen_8010EFBC
// shows it).
typedef struct BoxingLadderSlot {
    s16 id;                 // 0x0 boxer id at this ladder place
    s16 win;                // 0x2 wins
    s16 lose;               // 0x4 losses
    s16 kos;                // 0x6 KOs (the player's place gets D_80135E32_championKOs)
} BoxingLadderSlot;

// A glyph of the nameplate font (D_8012C8F0_nameplateGlyphs, one run per name; Boxing_DrawNameplate_80103F14 draws it,
// Boxing_NameplateWidth_80104D10 measures it).
typedef struct BoxingNameplateGlyph {
    u8 x;                   // 0x0 x offset of the glyph
    s8 y;                   // 0x1 y offset
    u8 u;                   // 0x2 texture u
    u8 v;                   // 0x3 texture v
    union {
        s16 term;           // 0x4 0x202 ends one name's run of glyphs
        struct {
            u8 w;           // 0x4 width
            u8 h;           // 0x5 height
        } s;
    } e;                    // 0x4
    s16 pad6;               // 0x06 file data: no code reads it, in retail or the 1999 prototype
} BoxingNameplateGlyph;

// defined elsewhere; declared here for the prototypes below
struct Boxer;
struct Glyph;
struct Mdl;
struct SndBankHdr;
struct Vec;

extern void Boxing_DrawModelPrims_80100CC0(u8 *base, u8 *sxy, u8 *zt, u32 *ot);
extern void Boxing_DrawBoxer_80101620(struct Boxer *o, s16 idx, MATRIX *mat, s32 otz, u16 view, u16 useAltHead);
extern void Boxing_DrawSpriteList_80101D1C(s16 *rec);
#ifndef DECLARES_Boxing_DrawSprite_80101F00
extern void Boxing_DrawSprite_80101F00(u32 *ot, s16 x, s16 y, s16 idx);
#endif
extern void Boxing_DrawText_80102150(u16 *s, s32 ot, struct Glyph *g, s16 uv, s16 clut, s16 tpage);
extern void Boxing_TextRect_80102540(u16 *s, RECT *out, struct Glyph *g);
extern void Boxing_DrawConfetti_80104434(void *mat, u32 *ot);
extern void Boxing_DrawModel_80104818(struct Mdl *m, void *mat, u32 *ot, s32 depthBias);
#ifndef DECLARES_Boxing_ShowBanner_80104A04
extern void Boxing_ShowBanner_80104A04(s16 idx, s16 val);
#endif
extern void Boxing_PrintText_80104BA4(void *msg);
#ifndef DECLARES_Boxing_PrintBoxerName_80104BE4
extern void Boxing_PrintBoxerName_80104BE4(s16 x, s16 y, s16 id);
#endif
extern void Boxing_GetTextRect_80104CB4(u16 *text, RECT *out);
extern void Boxing_EmptyStub_80104D08(s32 unused);
extern void Boxing_ResetBoxerState_80104DC8(struct Boxer *o, s32 unused);
extern void Boxing_InitBoxerPrims_80104FF0(struct Boxer *obj, s32 unusedArg);
#ifndef DECLARES_Boxing_UpdateTrainingTarget_8010806C
extern void Boxing_UpdateTrainingTarget_8010806C(struct Boxer *e);
#endif
extern void Boxing_StartAnimScript_8010A3CC(struct Boxer *o, u16 *p);
#ifndef DECLARES_Boxing_CrossNormalize_8010A51C
extern struct Vec Boxing_CrossNormalize_8010A51C(struct Vec *a, struct Vec *b);
#endif
extern void Boxing_DrawParticles_8010C420(s32 unused);
extern void Boxing_SpawnLightImpactParticles_8010C554(s16 x, s16 y, s16 z, SVECTOR *unused);
extern void Boxing_InitNumber_8010DC20(BoxingNumber *n, s16 v);
extern void Boxing_SetGaugeNeedle_8010E9E8(POLY_FT4 *poly, s16 value);
extern void Boxing_DrawTrainingHud_8010EAFC(s32 unused);
#ifndef DECLARES_Boxing_CountTrainingHit_80110650
extern void Boxing_CountTrainingHit_80110650(s16 gauge);
#endif
extern s32 Boxing_LoadTim_801107AC(u32 *p, s16 ix, s16 iy, s16 cx, s16 cy);
#ifndef DECLARES_Boxing_Atan2_80110B90
extern s16 Boxing_Atan2_80110B90(s16 x, s16 y);
#endif
extern u8 *Boxing_LoadFile_801112FC(char *name, u8 *dst);
extern u8 *Boxing_Decompress_801116E0(u8 *src, u8 *dst);
#ifndef DECLARES_Boxing_Rand_80111D38
extern s16 Boxing_Rand_80111D38(void);
#endif
extern void Boxing_ResetCpuTimer_80113174(struct Boxer *o, s32 unused);
#ifndef DECLARES_Boxing_FightFrame_8011493C
extern s32 Boxing_FightFrame_8011493C(void);
#endif
extern s32 Boxing_ScriptedSplitFrame_80114CA4(void);
extern s32 Boxing_ResultFrame_80114E44(void);
extern void Boxing_DrawArrows_80115334(RECT *o, s32 ot, u16 flags);
#ifndef DECLARES_Boxing_DrawMenu_801154EC
extern void Boxing_DrawMenu_801154EC(s32 *m, u16 flags, RECT *r);
#endif
#ifndef DECLARES_Boxing_PauseMenu_80115728
extern s32 Boxing_PauseMenu_80115728(void);
#endif
#ifndef DECLARES_Boxing_RunMatch_801158F8
extern s16 Boxing_RunMatch_801158F8(void);
#endif
#ifndef DECLARES_Boxing_RunDemo_80116B00
extern s16 Boxing_RunDemo_80116B00(void);
#endif
#ifndef DECLARES_Boxing_SetVibSmallTimer_80117FB8
extern void Boxing_SetVibSmallTimer_80117FB8(s32 idx, s16 val);
#endif
#ifndef DECLARES_Boxing_SetVibLargeTimer_80117FD0
extern void Boxing_SetVibLargeTimer_80117FD0(s32 idx, s16 val);
#endif

// src/minigames/specter_boxing/sound/snd.c
extern s16 Snd_OpenBank_80127710(u32 src, struct SndBankHdr *hdr, u32 spuAddr);
#ifndef DECLARES_Snd_SetMono_80127F4C
extern void Snd_SetMono_80127F4C(s16 on);
#endif
#ifndef DECLARES_Snd_PlaySEEx_80128E5C
extern s16 Snd_PlaySEEx_80128E5C(u8 rawId, u8 prog, u8 key, s16 volL, s16 volR, s16 pitch);
#endif
extern void Sound_StopAllSE_801290C0(s16 immediate);
extern void Snd_Tick_80121778(void);
extern void Snd_Init_80127078(void);
extern void Snd_Shutdown_801273A4(void);
extern s16 Snd_IsDmaBusy_801278B8(void);
extern s32 Snd_CloseBank_801278DC(s16 bank);
extern s16 Snd_OpenSeq_801279C0(s16 id, u8 *data);
extern s16 Snd_CloseSeq_80127BF4(s16 seq);
extern s16 Snd_SetSEVoiceLimit_80127C44(s16 limit);
extern void Snd_SetReverbType_80127CE8(s16 type);
extern void Snd_SetReverbDepth_80127DAC(s16 left, s16 right);
extern void Snd_SetReverbDelay_80127E3C(short value);
extern void Snd_SetReverbFeedback_80127EE4(short value);
extern void Snd_SetTickRate_80127F58(s16 mode);
extern void Snd_SetMasterVolume_80128098(s32 l, s32 r);
extern s16 Snd_SetSeqVolume_801280E0(s16 seq, s16 vol);
extern s16 Snd_SetBankSEVolume_80128300(s16 id, s16 vol);
extern void Snd_PlaySeq_80128780(s16 seq);
extern void Snd_StopOrPauseSeq_80128820(s16 seq, s16 mode);
extern s32 Snd_PlaySE_80128DFC(s32 bank, s32 prog, s32 key);
extern void Snd_StopSE_80128F40(s16 slot);
extern void Snd_SetSEVolScale_801291F8(s16 seq, s16 volL, s16 volR);

// src/minigames/specter_boxing/game/Boxing_EmptyStub_80104CF8.c
extern void Boxing_EmptyStub_80104CF8(void);

// src/minigames/specter_boxing/game/Boxing_EmptyStub_80104D00.c
extern void Boxing_EmptyStub_80104D00(void);

// src/minigames/specter_boxing/game/Boxing_EmptyStub_8010A22C.c
extern void Boxing_EmptyStub_8010A22C(void);

// src/minigames/specter_boxing/game/Boxing_Length3_801109D0.c
extern s32 Boxing_Length3_801109D0(s32 x, s32 y, s32 z);

// src/minigames/specter_boxing/game/Boxing_StopAllSE_8011216C.c
extern void Boxing_StopAllSE_8011216C(void);

// src/minigames/specter_boxing/system/Gcc_main_80100CB8.c
extern void Gcc_main_80100CB8(void);

// src/minigames/specter_boxing/game/Boxing_ClearScreen_801119F4.c
extern void Boxing_ClearScreen_801119F4(void);

// src/minigames/specter_boxing/game/Boxing_ClearVram_80111970.c
extern void Boxing_ClearVram_80111970(void);

// src/minigames/specter_boxing/game/Boxing_HideBanner_801049F8.c
extern void Boxing_HideBanner_801049F8(void);

// src/minigames/specter_boxing/game/Boxing_Hypot_80111B30.c
extern s32 Boxing_Hypot_80111B30(s32 x, s32 y);

// src/minigames/specter_boxing/game/Boxing_ResetCameraSweep_80110388.c
extern void Boxing_ResetCameraSweep_80110388(void);

// src/minigames/specter_boxing/game/Boxing_ResetModeSelect_801107A0.c
extern void Boxing_ResetModeSelect_801107A0(void);

// src/minigames/specter_boxing/game/Boxing_SeedRand_80111D28.c
extern void Boxing_SeedRand_80111D28(void);

// src/minigames/specter_boxing/game/Boxing_FadeOutBgm_801121B4.c
extern void Boxing_FadeOutBgm_801121B4(s16 frames);

// src/minigames/specter_boxing/game/Boxing_InitCd_80111EC4.c
extern void Boxing_InitCd_80111EC4(void);

// src/minigames/specter_boxing/game/Boxing_NameplateWidth_80104D10.c
extern s32 Boxing_NameplateWidth_80104D10(s16 n);

// src/minigames/specter_boxing/game/Boxing_RefillHealth_8010A234.c
extern void Boxing_RefillHealth_8010A234(void);

// src/minigames/specter_boxing/game/Boxing_TriangleLeg_80111C1C.c
extern s32 Boxing_TriangleLeg_80111C1C(s32 a, s32 b);

// src/minigames/specter_boxing/game/Boxing_UpdateParticles_80110394.c
extern void Boxing_UpdateParticles_80110394(void);

// src/minigames/specter_boxing/game/Boxing_ApplyHeadHit_80108280.c
extern SVECTOR *Boxing_ApplyHeadHit_80108280(struct Boxer *obj, MATRIX *mat, SVECTOR *v, s16 scale);

// src/minigames/specter_boxing/game/Boxing_InitCrowdNoise_80110490.c
extern void Boxing_InitCrowdNoise_80110490(void);

// src/minigames/specter_boxing/game/Boxing_PlaySE_80112038.c
extern s16 Boxing_PlaySE_80112038(s16 idx);

// src/minigames/specter_boxing/game/Boxing_ResetPrimBuffer_80104CD8.c
extern void Boxing_ResetPrimBuffer_80104CD8(void);

// src/minigames/specter_boxing/game/Boxing_StartCameraOrbit_80110364.c
extern void Boxing_StartCameraOrbit_80110364(s16 pitch);

// src/minigames/specter_boxing/game/Boxing_StopCrowdNoise_801104EC.c
extern void Boxing_StopCrowdNoise_801104EC(void);

// src/minigames/specter_boxing/game/Boxing_ResetBgm_80112208.c
extern void Boxing_ResetBgm_80112208(void);

// src/minigames/specter_boxing/game/Boxing_ResetBoxerPositions_8010A298.c
extern void Boxing_ResetBoxerPositions_8010A298(void);

// src/minigames/specter_boxing/game/Boxing_StepBothAnimScripts_8010A4E8.c
extern void Boxing_StepBothAnimScripts_8010A4E8(void);

// src/minigames/specter_boxing/game/Boxing_UpdateBodyPoints_8010B960.c
extern void Boxing_UpdateBodyPoints_8010B960(struct Boxer *p);

// src/minigames/specter_boxing/game/Boxing_ClearParticles_801101FC.c
extern void Boxing_ClearParticles_801101FC(void);

// src/minigames/specter_boxing/game/Boxing_Free_80111EF0.c
extern void Boxing_Free_80111EF0(void *ptr);

// src/minigames/specter_boxing/game/Boxing_LoadHeads_80110464.c
extern void Boxing_LoadHeads_80110464(void);

// src/minigames/specter_boxing/game/Boxing_InitHeap_80111D90.c
extern void Boxing_InitHeap_80111D90(void);

// src/minigames/specter_boxing/game/Boxing_InitStickTables_80110E80.c
extern void Boxing_InitStickTables_80110E80(s16 a, s16 b);

// src/minigames/specter_boxing/game/Boxing_ResetRecords_801139A4.c
extern void Boxing_ResetRecords_801139A4(void);

// src/minigames/specter_boxing/game/Boxing_ApplySoundMode_8011218C.c
extern void Boxing_ApplySoundMode_8011218C(void);

// src/minigames/specter_boxing/game/Boxing_CameraFight_8010BE34.c
extern void Boxing_CameraFight_8010BE34(void);

// src/minigames/specter_boxing/game/Boxing_InitCpuParams_8011311C.c
extern void Boxing_InitCpuParams_8011311C(struct Boxer *o, s32 index);

// src/minigames/specter_boxing/game/Boxing_ReadStick_80111120.c
extern void Boxing_ReadStick_80111120(s16 x, s16 y);

// src/minigames/specter_boxing/game/Boxing_SetCrowdFade_8011057C.c
extern void Boxing_SetCrowdFade_8011057C(s16 rate);

// src/minigames/specter_boxing/game/Boxing_TitleMenu_801168C0.c
extern s16 Boxing_TitleMenu_801168C0(s16 arg);

// src/minigames/specter_boxing/game/Boxing_BuildLadder_80117648.c
extern void Boxing_BuildLadder_80117648(s16 playerId);

// src/minigames/specter_boxing/game/Boxing_ClearOTs_80117EC4.c
extern void Boxing_ClearOTs_80117EC4(void);

// src/minigames/specter_boxing/game/Boxing_ResetRound_8010A19C.c
extern void Boxing_ResetRound_8010A19C(void);

// src/minigames/specter_boxing/game/Boxing_Training_80117E3C.c
extern void Boxing_Training_80117E3C(void);

// src/minigames/specter_boxing/game/Boxing_PlaySEPan_801120A0.c
extern s16 Boxing_PlaySEPan_801120A0(s16 idx, s16 volL, s16 volR, s16 pitch);

// src/minigames/specter_boxing/game/Boxing_ResetBoxerAnims_8010A254.c
extern void Boxing_ResetBoxerAnims_8010A254(void);

// src/minigames/specter_boxing/game/Boxing_VsMode_80117D7C.c
extern void Boxing_VsMode_80117D7C(void);

// src/minigames/specter_boxing/game/Boxing_PollPads_80113448.c
extern void Boxing_PollPads_80113448(void);

// src/minigames/specter_boxing/game/Boxing_UpdateVibration_80113188.c
extern void Boxing_UpdateVibration_80113188(void);

// src/minigames/specter_boxing/game/Boxing_CameraSweep_8010BD58.c
extern void Boxing_CameraSweep_8010BD58(void);

// src/minigames/specter_boxing/game/Boxing_CpuControl_80112378.c
extern void Boxing_CpuControl_80112378(struct Boxer *o);

// src/minigames/specter_boxing/game/Boxing_ResetCamera_80110324.c
extern void Boxing_ResetCamera_80110324(void);

// src/minigames/specter_boxing/game/Boxing_UpdateBoxer_80108468.c
extern void Boxing_UpdateBoxer_80108468(struct Boxer *o);

// src/minigames/specter_boxing/game/Boxing_UpdateCrowdNoise_8010D8FC.c
extern void Boxing_UpdateCrowdNoise_8010D8FC(void);

// src/minigames/specter_boxing/game/Boxing_DrawNameplate_80103F14.c
extern void Boxing_DrawNameplate_80103F14(void *ot, s16 x, s16 y, s16 line);

// src/minigames/specter_boxing/game/Boxing_PoseFromAnim_8010A720.c
extern void Boxing_PoseFromAnim_8010A720(struct Boxer *o, s16 x, s16 y, s16 z, s32 facing, s32 fallAngle);

// src/minigames/specter_boxing/game/Boxing_DrawBackdrop_8010CCCC.c
extern void Boxing_DrawBackdrop_8010CCCC(void);

// src/minigames/specter_boxing/game/Boxing_InitConfetti_801042F8.c
extern void Boxing_InitConfetti_801042F8(void);

// src/minigames/specter_boxing/game/Boxing_UpdateBgmFade_80112224.c
extern void Boxing_UpdateBgmFade_80112224(void);

// src/minigames/specter_boxing/game/Boxing_PlayBgm_8011187C.c
extern void Boxing_PlayBgm_8011187C(s16 idx);

// src/minigames/specter_boxing/game/Boxing_SplitViewFrame_80114B30.c
extern s32 Boxing_SplitViewFrame_80114B30(void);

// src/minigames/specter_boxing/game/Boxing_UpdateBoxerControl_801067FC.c
extern void Boxing_UpdateBoxerControl_801067FC(struct Boxer *o);

// src/minigames/specter_boxing/game/Boxing_CameraOrbit_8010BC14.c
extern void Boxing_CameraOrbit_8010BC14(void);

// src/minigames/specter_boxing/game/Boxing_DrawWindow_80118290.c
extern void Boxing_DrawWindow_80118290(RECT *r);

// src/minigames/specter_boxing/game/Boxing_InitBoxers_801053FC.c
extern void Boxing_InitBoxers_801053FC(void);

// src/minigames/specter_boxing/game/Boxing_InitTrainingHud_8010E0B4.c
extern void Boxing_InitTrainingHud_8010E0B4(void);

// src/minigames/specter_boxing/game/Boxing_VSyncCallback_80113888.c
extern void Boxing_VSyncCallback_80113888(void);

// src/minigames/specter_boxing/game/Boxing_BeginFrame_801135E8.c
extern void Boxing_BeginFrame_801135E8(s16 useAnalog);

// src/minigames/specter_boxing/game/Boxing_UpdateFight_80114818.c
extern void Boxing_UpdateFight_80114818(void);

// src/minigames/specter_boxing/game/Boxing_UpdateDowned_8010559C.c
extern void Boxing_UpdateDowned_8010559C(struct Boxer *o);

// src/minigames/specter_boxing/game/Boxing_Championship_801179EC.c
extern s16 Boxing_Championship_801179EC(void);

// src/minigames/specter_boxing/game/Boxing_DrawFrame_80114F98.c
extern void Boxing_DrawFrame_80114F98(RECT *r, void *ot, u16 flags);

// src/minigames/specter_boxing/game/Boxing_RunTraining_80116D74.c
extern s16 Boxing_RunTraining_80116D74(void);

// src/minigames/specter_boxing/game/Boxing_DrawParticle_8010C1C8.c
extern void Boxing_DrawParticle_8010C1C8(BoxingParticle *o, u32 *ot, s16 flag);

// src/minigames/specter_boxing/game/Boxing_ResetTrainingStats_8010DD78.c
extern void Boxing_ResetTrainingStats_8010DD78(void);

// src/minigames/specter_boxing/game/Boxing_SetVibLevel_80117FE8.c
extern void Boxing_SetVibLevel_80117FE8(s16 i, s16 v);

// src/minigames/specter_boxing/game/Boxing_PoseFromIK_8010AD80.c
extern void Boxing_PoseFromIK_8010AD80(struct Boxer *obj);

// src/minigames/specter_boxing/game/Boxing_UpdateTrainingMeter_8010E4B4.c
extern void Boxing_UpdateTrainingMeter_8010E4B4(void);

// src/minigames/specter_boxing/game/Boxing_StepAnimScript_8010A02C.c
extern void Boxing_StepAnimScript_8010A02C(struct Boxer *o);

// src/minigames/specter_boxing/game/Boxing_DrawHud_80103A20.c
extern void Boxing_DrawHud_80103A20(s16 advance);

// src/minigames/specter_boxing/game/Boxing_RunGame_80116FCC.c
extern s16 Boxing_RunGame_80116FCC(s16 arg);

// src/minigames/specter_boxing/game/Boxing_UpdateBoxers_80108668.c
extern void Boxing_UpdateBoxers_80108668(void);

// src/minigames/specter_boxing/game/Boxing_SpawnHitSparks_8010C88C.c
extern void Boxing_SpawnHitSparks_8010C88C(s16 x, s16 y, s16 z, s16 n, SVECTOR *dir);

// src/minigames/specter_boxing/game/Boxing_SelectBoxer_8010CE00.c
extern s16 Boxing_SelectBoxer_8010CE00(s16 id, s16 player, u16 flags);

// src/minigames/specter_boxing/game/Boxing_AdviceScreen_8010FAD8.c
extern void Boxing_AdviceScreen_8010FAD8(void);

// src/minigames/specter_boxing/game/Boxing_ModeSelect_8010F348.c
extern s16 Boxing_ModeSelect_8010F348(s16 initial);

// src/minigames/specter_boxing/game/Boxing_ChampionEnding_801164FC.c
extern void Boxing_ChampionEnding_801164FC(s16 digit);

// src/minigames/specter_boxing/game/Boxing_LadderScreen_8010EFBC.c
extern s32 Boxing_LadderScreen_8010EFBC(s16 sel);

// src/minigames/specter_boxing/game/Boxing_DrawScene_801027E0.c
extern void Boxing_DrawScene_801027E0(s32 notPaused, s16 mode);

// Globals other files use too. One defined in C is defined in the file that owns it; the rest live in the image's disassembly.
extern char D_80100040_errFmt[];
#ifndef DECLARES_D_8010004C_cdPrefix
extern struct CdPath D_8010004C_cdPrefix;
#endif
extern u8 D_8012C518_fontGlyphs[][6];
extern BoxingNameplateGlyph D_8012C8F0_nameplateGlyphs[];
#ifndef DECLARES_D_8012CCF0_basePose
extern s16 D_8012CCF0_basePose[];
#endif
extern s16 D_8012CEC4_particleLife[];
extern s16 D_8012CED4_particleTex[];
extern s32 D_8012CEE4_sparkSpreadMatrixA[];
extern s32 D_8012CF04_sparkSpreadMatrixB[];
extern s16 D_8012E354_sinTable[];
extern s16 D_8012EB54_seTable[];
extern Bytes16 D_8012ED0C_splitDividers[];
extern s16 D_8012EDF8_strengthTable[];
extern char D_8012EE60_bxsaruPackEntry[];
extern u16 D_8012EEC0_roundClockText[];
extern u8 *D_8012F044_boxerNames[];
extern s16 D_80135C3C_digitDivisors2[4];
extern s16 D_80135D00_frameCount;
#ifndef DECLARES_D_80135D04_options
extern s32 D_80135D04_options;
#endif
extern s16 D_80135D08_gameFlags;
extern s16 D_80135D0A_playerFlags;
extern s16 D_80135D0C_menuPadPort;
extern s16 D_80135D0E_bannerTimer;
extern s32 D_80135D10_bannerSprites;
extern s16 D_80135D18_rosterCount;
extern s16 D_80135D1A_sceneTimer;
extern s16 D_80135D1C_textTpage;
extern s32 D_80135D20_padHeld;
extern s32 *D_80135D24_altBoneVerts;
extern s16 D_80135D2C_downTimer;
extern s16 D_80135D2E_downCount;
extern s16 D_80135D30_textClut;
extern s32 D_80135D34_pad1Held;
extern s32 D_80135D38_pad2Held;
#ifndef DECLARES_D_80135D40_camRot
extern s16 D_80135D40_camRot;
#endif
extern s16 D_80135D42_camRotY;
#ifndef DECLARES_D_80135D44_camRotZ
extern s16 D_80135D44_camRotZ;
#endif
#ifndef DECLARES_D_80135D48_models
extern s32 *D_80135D48_models;
#endif
extern s16 D_80135D4C_stickX;
extern s16 D_80135D4E_stickY;
extern u32 *D_80135D50_hudOt;
extern s16 D_80135D54_bestTrainingHits;
extern s16 D_80135D58_timClut;
extern s16 D_80135D5A_timImageH;
extern s16 D_80135D5C_bestPunchPower;
extern s16 D_80135D64_timTpage;
extern s16 D_80135D66_timImageW;
#ifndef DECLARES_D_80135D6C_leftStickX
extern s16 D_80135D6C_leftStickX;
#endif
#ifndef DECLARES_D_80135D70_leftStickY
extern s16 D_80135D70_leftStickY;
#endif
#ifndef DECLARES_D_80135D74_rightStickX
extern s16 D_80135D74_rightStickX;
#endif
#ifndef DECLARES_D_80135D78_rightStickY
extern s16 D_80135D78_rightStickY;
#endif
extern s16 D_80135D7C_timUv0;
extern s16 D_80135D7E_timUv1;
extern s16 D_80135D80_timUv2;
extern s16 D_80135D82_timUv3;
#ifndef DECLARES_D_80135D84_anims
extern u8 *D_80135D84_anims;
#endif
extern s16 D_80135D88_matchResult;
extern s32 D_80135D8C_padPressed;
#ifndef DECLARES_D_80135D90_curOt
extern u32 *D_80135D90_curOt;
#endif
#ifndef DECLARES_D_80135D94_curOt2
extern u32 *D_80135D94_curOt2;
#endif
extern s16 D_80135D98_bufIdx;
extern s32 D_80135DA4_pad1Pressed;
extern s32 D_80135DA8_pad2Pressed;
extern s16 D_80135DB8_getUpInputLock;
extern s32 *D_80135DBC_bxsndf;
extern s16 D_80135DC0_bgmSeq;
extern s16 D_80135DC2_bgmIndex;
#ifndef DECLARES_D_80135DC4_scoreBalance
extern s16 D_80135DC4_scoreBalance;
#endif
extern s16 D_80135DC6_seBank;
extern s16 D_80135DC8_bgmBank;
extern s16 D_80135DCA_bgmFadeStep;
extern s16 D_80135DCC_bgmVolume;
extern s16 D_80135DD0_crowdLevel;
extern s16 D_80135DD2_newRecordDelay;
extern s16 D_80135DD4_modeSelectCursor;
extern s16 D_80135DD6_crowdFadeRate;
extern s16 D_80135DD8_camSweepDone;
extern s16 D_80135DDC_crowdVoices[3];
extern s16 D_80135DE6_orbitYawStep;
extern s16 D_80135DE8_orbitPitch;
extern s16 D_80135DEA_orbitYawBase;
extern s16 D_80135DEC_trainingHits;
extern s16 D_80135DEE_gaugeTarget;
extern s16 D_80135DF0_gaugeNeedle;
extern s16 D_80135DF2_gaugeHoldTimer;
extern s16 D_80135DF4_newRecordBlink;
extern s16 D_80135DF6_gaugeNeedleVel;
extern s16 D_80135DF8_sessionMaxPower;
extern s16 D_80135DFA_lastPunchPower;
extern s16 D_80135DFC_lastPowerHoldTimer;
extern s16 D_80135E00_randSeed;
extern s32 D_80135E04_lastFileSize;
extern s16 D_80135E08_deadzoneInner;
extern struct Block *D_80135E0C_heapHead;
extern u8 *D_80135E10_heapEnd;
extern void (*D_80135E18_frameFunc)(void);
extern s16 D_80135E1C_clockSeconds;
extern s16 D_80135E1E_round;
#ifndef DECLARES_D_80135E20_loadedModel
extern s16 D_80135E20_loadedModel;
#endif
extern s16 D_80135E22_loadedModelP2;
extern volatile u16 D_80135E28_vsyncCount;
extern s16 D_80135E2A_cpuStrength;
#ifndef DECLARES_D_80135E2C_padState
extern s16 D_80135E2C_padState[2];
#endif
extern volatile u16 D_80135E30_vsyncFlags;
extern s16 D_80135E32_championKOs;
extern s16 D_80135E34_menuCursor;
extern s16 D_80135E36_menuTimer;
extern s16 D_80135E38_vibSmallTimer[2];
extern s16 D_80135E3C_vibLevel[2];
extern s16 D_80135E40_vibLargeTimer[2];
extern s16 D_80135E44_secondFrames;
extern s16 D_80135E46_ladderPlace;
extern s16 D_80135E48_player1Boxer;
extern s16 D_80135E4A_notPaused;
extern s16 D_80135E4C_player2Boxer;
extern s16 D_80135E50_bestKoTimes[];
extern s16 D_80135E78_roster[];
#ifndef DECLARES_D_80135EA0_textures
extern Tex D_80135EA0_textures[];
#endif
extern u16 D_80135F98_digitTexUv[];
extern MATRIX D_801360E0_camMatrix;
extern BoxingConfetti D_80146100_confetti[0x50];
#ifndef DECLARES_D_80146380_boxers
extern Boxer D_80146380_boxers[];
#endif
extern u32 D_801473D0_hudOts[2][0x10];
extern MATRIX D_80147450_camMatrix2;
extern BoxingConfettiShape D_80147470_confettiShapes[0x20];
extern BoxingLadderSlot D_80147770_ladder[6];
extern u32 D_801477A0_ots[2][2][0x400];
#ifndef DECLARES_D_8014B7A0_boxerModelBufs
extern u8 D_8014B7A0_boxerModelBufs[2][0x7400];
#endif
#ifndef DECLARES_D_80159FA0_boxerModelCopies
extern u8 D_80159FA0_boxerModelCopies[];
#endif
#ifndef DECLARES_D_801687C0_bestPowerNum
extern BoxingNumber D_801687C0_bestPowerNum;
#endif
extern DR_MODE D_80168908_tex16DrawModes[2];
extern SPRT D_80168920_bestHitsPanel[2];
extern SPRT D_80168948_bestPowerPanel[2];
extern BoxingParticle D_80168970_particles[8];
extern SPRT D_80168AB0_newRecordSprites[2];
#ifndef DECLARES_D_80168AD8_hitsNum
extern BoxingNumber D_80168AD8_hitsNum;
#endif
extern POLY_G4 D_80168C20_gaugeNeedlePoly[2];
extern POLY_G4 D_80168C68_bestPowerNeedlePoly[2];
#ifndef DECLARES_D_80168CB0_lastPowerNum
extern BoxingNumber D_80168CB0_lastPowerNum;
#endif
extern DR_MODE D_80168DF8_tex15DrawModes[2];
extern SPRT D_80168E10_hitsPanel[2];
extern SPRT D_80168E38_gaugeDialSprites[2];
extern SPRT D_80168E60_lastPowerPanel[2];
#ifndef DECLARES_D_80168E88_bestHitsNum
extern BoxingNumber D_80168E88_bestHitsNum;
#endif
#ifndef DECLARES_D_80168FD0_pathBuf
extern struct CdPath D_80168FD0_pathBuf;
#endif
extern s32 D_80169030_deadzoneScale[0x81];
#ifndef DECLARES_D_80169238_deadzoneRing
extern s16 D_80169238_deadzoneRing[0x400][2];
#endif
#ifndef DECLARES_D_8016A250_packToc
extern s32 D_8016A250_packToc;
#endif
#ifndef DECLARES_D_8016A3A0_padBufs
extern PadRecv D_8016A3A0_padBufs[2];
#endif
extern DR_ENV D_8016A3E8_drawEnvPrims[2];
extern MinigamePadAct D_8016A468_padAct[];
extern DISPENV D_8016A478_dispEnvs[2];
extern DR_AREA D_8016A4A0_splitDrawAreas[2][2];
extern DRAWENV D_8016A4D0_drawEnvs[2];
extern DR_OFFSET D_8016A588_splitDrawOffsets[2][2];
#ifndef DECLARES_D_801FFFFF_heapPanic
extern struct Panic D_801FFFFF_heapPanic;
#endif

// D_80135D08_gameFlags (MINI2). TRAINING: the mode-select row "TRAINING" runs Boxing_RunGame with 0x800, the only case of
// its switch that sets 0x10 (Boxing_AdviceScreen_8010FAD8 also stores 0x210), and the game then showed the training gauge with the training target (verified.tsv mini2
// 80168E38, game). BOXER0_LOST / BOXER1_LOST: Boxing_UpdateBoxers_80108668 marks boxer k the loser with 0x4000 << k and Boxing_RunMatch_801158F8 reads it; in the
// game 0xAC00 came with the "Winner BRUNO" banner and 0xEC00 (both) with "Draw" (verified.tsv mini2 8012EF4C /
// 8012EF68, game). The other bits stay numbers.
// SPLIT_VIEW (round 20, from the round-19 record experiments/runtime/evidence/exp-r19-box-gameflags, both boxers made CPU
// by RAM holds, see the phase set below): set in exactly
// the frames the screen was split in two views (0x2500 the "BRUNO vs FRANK" introduction, 0x2300 the "INTERVAL"),
// clear in the full-screen fight (0x200) and the round calls (0x600); Boxing_DrawScene_801027E0 draws the second
// view only while it is set.
#define BOXING_GAME_SPLIT_VIEW 0x2000
// VS_MODE (round 21, code-proof): Boxing_RunGame_80116FCC sets 0x1000 only for its arguments 0x1000 and 0x3000, and the
// only callers pass 0x1000 (Boxing_VsMode_80117D7C, the "VS MODE" row), 0, 0x800 and 0x6000; its readers are the fight
// camera, the particles, Boxing_DrawScene_801027E0 and Boxing_PauseMenu_80115728 (with TRAINING), Boxing_InitBoxers_801053FC
// and Boxing_RunMatch_801158F8's ladder update, which it skips.
#define BOXING_GAME_VS_MODE 0x1000
#define BOXING_GAME_TRAINING 0x10
#define BOXING_GAME_BOXER0_LOST 0x4000
#define BOXING_GAME_BOXER1_LOST 0x8000
// DOWN bits and DOWN_COUNT (round 23): Boxing_UpdateBoxers_80108668 keeps 0x40 << k set while boxer k's downTimer is
// running and clears it otherwise; Boxing_UpdateBoxer_80108468 sets 0x20 once a downed boxer's downTimer is below 0x1F5;
// Boxing_DrawScene_801027E0 then draws the count (from the code). Seen in experiments/runtime/evidence/exp-r23-box-ko2
// (round 12's championship route, the player's boxer BRUNO given no input; forced: the fight clock held at 0, BRUNO's
// health and maxHealth written to 0x400 once when the fight started, his damageBuildup written to 0x7000 once at his
// knock-down so he could not get up; the record's note has the addresses): the CPU's punch knocked BRUNO down at tick
// 1468 and 0x40 was set (the "DOWN" box under the health bars is on screen before and after the knock-down, so it does
// not show this bit); 0x20 followed 51 VSyncs later (tick 1519), and the screenshots (8 VSyncs apart) show "DOWN!" from
// tick 1528 and the blinking "Rotate stick!" from 1536. 0x80 is the same code for boxer 1, seen in round 25
// (exp-r25-box-b1down: the same route, both boxers made CPU by round 19's two RAM holds, the fight clock held at 0,
// boxer 1's health and maxHealth written to 0x400 once when the fight started): set at tick 1559 when boxer 1's health
// fell to -696, 0x20 followed at 1610 ("DOWN!" in the screenshot at 1616), and both cleared at 2045 as he got up.
// exp-r23-box-ko (same run without the damageBuildup write) shows 0x40 and 0x20 cleared together when BRUNO got up by
// himself (ticks 1468-1966).
#define BOXING_GAME_DOWN_COUNT 0x20
#define BOXING_GAME_BOXER0_DOWN 0x40
#define BOXING_GAME_BOXER1_DOWN 0x80

// The phase in bits 8-11 of D_80135D08_gameFlags, a value, not separate bits (Boxing_RunMatch_801158F8 writes it as
// (gameFlags & 0x10FF) | phase). Round 19, a CPU-vs-CPU championship bout with a screenshot at every change
// (experiments/runtime/evidence/exp-r19-box-gameflags; both boxers made CPU by two RAM holds at Boxing_UpdateBoxers_80108668's
// entry, gameFlags' upper half at 0x1000 and the word at 0x80146AF8): 0x500 the split-view "BRUNO vs FRANK" introduction, 0x200
// the round being fought (the clock runs; "FIGHT!"), 0x300 the split-view "INTERVAL" between rounds. 0x600 came with
// both the "ROUND 1" call and the end of the round, 0x100 before the bout (the ladder screen sets it; no screenshot):
// 0x600 was named in round 24 and 0x100, 0x400 and 0x800 in round 23 (below). VERDICT (round 22): Boxing_RunMatch_801158F8 writes 0xC00
// only after all three rounds ran (code); round 12's exp-l-Q0-bx-dec-close, with the round, clock and round scores held
// to end the bout on points, recorded 0x8C00 then 0xAC00 and the screen showed "Verdict", then "Winner BRUNO" (steps
// 16-35). A round-22 CPU-vs-CPU bout to reach 0x800 naturally stopped when the emulator died in round 1
// (exp-r22-box-bout). 0x200 also stood for 2 VSyncs (ticks 514-515)
// before the introduction: Boxing_RunGame_80116FCC stores gameFlags = 0x200 (its default case) and Boxing_RunMatch_801158F8
// then writes 0x500 (from the code), so FIGHT is the phase RunMatch sets, not every 0x200 in the record.
#define BOXING_PHASE_FIGHT 0x200
#define BOXING_PHASE_INTERVAL 0x300
#define BOXING_PHASE_INTRO 0x500
#define BOXING_PHASE_VERDICT 0xC00
// KO, DEMO_OPENING, MENU (round 23). KO: Boxing_RunMatch_801158F8 writes 0x800 when a boxer was counted out during a
// round (from the code); seen in exp-r23-box-ko2 (forced setups above): 0x4860 at tick 2018 (BRUNO's LOST bit, KO, the
// DOWN bits), the screen then showed "KO!" with the count's "10", and "Winner FRANK" from tick 2168 (screenshots 8
// VSyncs apart). DEMO_OPENING: Boxing_RunDemo_80116B00 writes 0x400 for its first 100 frames and then clears the phase
// (from the code); seen with the MINI2 title left alone (exp-r23-box-title-idle, no input, no RAM writes): 0x400 at
// ticks 2824-2923, the attract demo's opening (the title logo over two boxers in the ring, the camera circling them),
// then 0 while the demo bout ran. MENU: Boxing_ModeSelect_8010F348 and Boxing_LadderScreen_8010EFBC store gameFlags =
// 0x100 (from the code); seen in exp-r23-box-route-menus (round 12's route, no RAM writes): 0x100 from tick 95 to 513,
// with the "SELECT MODE", "SELECT BOXER" and "SBC RANKING" screens; the title menu before it was 0. The (gameFlags &
// 0x500) == 0x100 tests in Boxing_UpdateBoxer_80108468 and Boxing_UpdateBoxers_80108668 also match the interval (0x300),
// so they keep the number.
#define BOXING_PHASE_MENU 0x100
#define BOXING_PHASE_DEMO_OPENING 0x400
#define BOXING_PHASE_KO 0x800
// ROUND_HOLD (round 24): Boxing_RunMatch_801158F8 writes 0x600 for the 100 frames before each round's fight (the round
// banner, then "FIGHT!") and for the 100 frames after it ends, with the fight clock not counting (from the code).
// Seen in experiments/runtime/evidence/exp-r24-box-600 (round 12's championship route, both boxers made CPU by round
// 19's two RAM holds at Boxing_UpdateBoxers_80108668 entry; at tick 1024, when the fight started, the fight clock
// written once to 57 and boxer 1's health and maxHealth once to 0x40; screenshots every 8 VSyncs in 0x600): 0x600 at
// ticks 917-1016 with "ROUND 1" on screen (920-1008) and then "FIGHT!" (1016), and at ticks 1170-1269 after the clock
// reached 60, the two boxers standing with no banner and no clock text (1176-1264); 0x300 (the interval) followed.
// Boxing_RunTraining_80116D74 writes the same value (code) but training was not run, so its two sites keep the number.
#define BOXING_PHASE_ROUND_HOLD 0x600

#endif // BOXING_H
