#include "ctx.h"

typedef struct {
    u8 state;                           // 0 free, 3 flying, 1 ended (Projectile_End), 2 timed out; 1 and 2 are freed next frame
    u8 flags;                           // low nibble motion (1 = gravity added to velY); & 0x60 surface response (0 = step back and end, 0x20 = velY * -7/8, else velY / -2 and velX/velZ halved); 0x10 trail on (Projectile_SetTrail)
    u8 pad2[0x21];
    u8 trailTexture;                    // trail strip texture: index into D_800B1C58_stripTextures (8-byte entries)
    u8 trailWidth;                      // trail strip width (Effect_DrawStrip's k)
    u8 trailLength;                     // trail length: the strip runs from pos back along -dir * trailLength >> 8
} UnkStruct80084C44;

typedef struct {
    u8 texture;                         // strip texture index (Projectile.trailTexture); D_800B2A10_trailStyles entry
    u8 width;                           // strip width (Projectile.trailWidth); D_800B2A10_trailStyles entry
    u8 length;                          // trail length (Projectile.trailLength); D_800B2A10_trailStyles entry
} UnkColor;

extern UnkColor D_800B2A10_trailStyles[];

void Projectile_SetTrail_80084C44(UnkStruct80084C44 *p, s32 trail) {
    p->flags |= 0x10;
    p->trailTexture = D_800B2A10_trailStyles[trail].texture;
    p->trailWidth = D_800B2A10_trailStyles[trail].width;
    p->trailLength = D_800B2A10_trailStyles[trail].length;
}
