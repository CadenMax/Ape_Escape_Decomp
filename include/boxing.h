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
    u8 pad6[2];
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
    s32 unk1C;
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
    s16 pad6;
} BoxingNameplateGlyph;

#endif // BOXING_H
