#ifndef EFFECT_H
#define EFFECT_H

// The particle effects and the player's water / hurt effect state. Evidence: docs/engine.md.

// A particle's position; the byte after z is its colour fade.
typedef struct EffectPos {
    s16 vx;                 // 0x00
    s16 vy;                 // 0x02
    s16 vz;                 // 0x04
    s8 fade;                // 0x06 subtracted from each colour channel every frame (ops 39/40)
    u8 pad;                 // 0x07
} EffectPos;

// A texture coordinate pair, read as a halfword or as u/v bytes.
typedef union EffectUV {
    u16 w;
    u8 b[2];
} EffectUV;

// The FT4 colour word: r, g, b and the primitive code byte.
typedef union EffectColor {
    u32 w;
    u8 b[4];
} EffectColor;

// One particle: D_800B99C0_effects[100], 0x34 bytes each. Effect_Alloc_800695A8 hands out a
// free slot (round robin from D_800BAE10_effectNext), Effect_SpawnOne_8006968C starts script `type`
// in it, Effects_Update_80069C4C steps the script and Effects_Draw_80069980 draws each one as an FT4
// sprite of w x h. The script is a halfword bytecode (the switch in Effects_Update).
typedef struct EffectParticle {
    u8 type;                // 0x00 script id, 0 = free slot (Effect_Alloc_800695A8); "Type[%d] Illegal command" prints it
    u8 mode;                // 0x01 0 = moves by its velocity every frame, 1 = holds still from a wait of ops 10/11 until op 12/13/14
    u8 noEvict;                    // 0x02 script ops 25/26/27 set 0/1/2 (Effects_Update_80069C4C); when no slot is free,
                            //      Effect_Alloc_800695A8 takes the next one with noEvict == 0, so nonzero keeps a live effect
                            //      from being reused (slot 0 is returned if every slot is nonzero). Nothing tells 1 from 2
    s8 sp;                  // 0x03 loop stack depth, -1 = empty ("LoopDepth error" at 2)
    s16 *pc;                // 0x04 script cursor
    s16 *ret[2];            // 0x08 loop start per depth (ops 1/2, op 3 jumps back)
    u8 cnt[2];              // 0x10 loop count per depth
    u8 w;                   // 0x12 sprite width, 0 = not drawn (ops 33-36); op 52 passes it as the strip width
    u8 h;                   // 0x13 sprite height
    EffectPos pos;          // 0x14 world position (ops 8/9), fade at 0x1A
    s16 vx;                 // 0x1C velocity (ops 15-24)
    s16 vy;                 // 0x1E
    s16 vz;                 // 0x20
    s16 wait;               // 0x22 frames left before the script runs again
    EffectUV uv0;           // 0x24 (Effects_Draw reads uv0 + clut as one word, the FT4 u0v0/clut word)
    u16 clut;               // 0x26 CLUT id, row 0x1F0+n at x 704 (ops 48/49)
    EffectUV uv1;           // 0x28 (Effects_Draw reads uv1 + tpage as one word, the FT4 u1v1/tpage word)
    u16 tpage;              // 0x2A tpage word; ops 42-45 pick semi-transparency mode 0-3 (0x1C/0x3C/0x5C/0x7C), 0x7C at spawn
    EffectUV uv2;           // 0x2C
    EffectUV uv3;           // 0x2E
    EffectColor color;      // 0x30 FT4 colour + code (0x2C000000 at spawn; bit 1 of the code = semi-transparent, bit 0 = raw texture)
} EffectParticle;

// D_800BAE38_playerEffect: the player's splash and hurt effect state (8 bytes; D_800BAE40_captureEffect follows).
// Player_ResetEffects_8006B83C clears it. Aliases kept as they are: D_800BAE3B_playerInWater = inWater,
// D_800BAE3C_waterEffectSurfaceY = surfaceY, D_800BAE3E_hurtEffectTimer = hurtTimer.
typedef struct WaterEffect {
    u8 splashTimer;         // 0x00 frames of splash particles 0x12/0x15 above Spike: moveY / 2 (max 0x14) on Player_SplashIn_8006B8A8
    u8 dripTimer;           // 0x01 frames of droplets 0x11: 0x34 after Player_SplashOut_8006B9B0, cleared on a splash in
    u8 hurtKind;            // 0x02 Player_StartHurtEffect_8006C348(kind): 1 particles 0x24+3 and colourTarget 0xFF0000, 2 particles 2 + 0x1C/7 + Effect_SpawnPuffSmall_8006D5E8, 3 zigzags
    u8 inWater;             // 0x03 Spike is in a water area (area >> 12 == 1) (alias D_800BAE3B_playerInWater)
    s16 surfaceY;           // 0x04 water surface y at the entry point (also D_800B4E50_waterSurfaceY; alias D_800BAE3C_waterEffectSurfaceY)
    u16 hurtTimer;          // 0x06 50 at the start of a hurt effect, counts down (alias D_800BAE3E_hurtEffectTimer)
} WaterEffect;

extern void Effect_Explosion_8006B450(s16, s16, s16);

#endif
