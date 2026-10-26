// boxing.h: MINI2.EXE's game (src/minigames/specter_boxing): the objects its functions share, besides the boxers
// (include/boxer.h) and the packet cursor (include/mini2_sprt.h). Keep this header C89 and GCC
// 2.7.2-clean, like ctx.h.
#ifndef BOXING_H
#define BOXING_H

#include "libgpu.h"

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

#endif // BOXING_H
