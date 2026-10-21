#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct AnimEntry {
    u16 start;                          // first frame
    u16 end;                            // last frame
} AnimEntry;

typedef struct Sprite {
    u16 x;                              // 0x00 beam point position (AimBeam: midpoint of attach0/attach1)
    u16 y;                              // 0x02
    u16 z;                              // 0x04
    u16 dirX;                           // 0x06 direction.vx (VectorNormalSS of player - point, in AimBeam), then rescaled *15>>10; UpdateBeam adds it to x
    u16 dirY;                           // 0x08 direction.vy slot for VectorNormalSS; AimBeam then overwrites it with ((dirX*15>>10)*15>>10) (not a y value); UpdateBeam adds it to x
    u16 dirZ;                           // 0x0A direction.vz slot for VectorNormalSS; AimBeam then overwrites it with the same value as dirY (not a z value); UpdateBeam adds it to x
    u8 padC[0x78 - 0xC];
} Sprite;

extern Sprite D_801418F8_type6ABeam;
extern Game D_800EC410_game;

extern void ZakoAI_Type6A_AimBeam_8013E3B4(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void ZakoAI_Type6A_BeamGlow_8013E310(Zako *, Sprite *, s32, s32);
extern void Effect_DrawBolt_8006F2D4(void *, Sprite *, u16);

void ZakoAI_Type6A_UpdateBeam_8013E49C(Zako *z, void *from) {
    if (z->animFrame == ((AnimEntry *)z->animTable)[z->anim].end) {
        // all three steps go to x (true to the bytes): y and z never move
        D_801418F8_type6ABeam.x += D_801418F8_type6ABeam.dirX;
        D_801418F8_type6ABeam.x += D_801418F8_type6ABeam.dirY;
        D_801418F8_type6ABeam.x += D_801418F8_type6ABeam.dirZ;
    } else {
        ZakoAI_Type6A_AimBeam_8013E3B4(z);
    }

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        z->state = 2;
        z->flags.w |= 1;
    }

    ZakoAI_Type6A_BeamGlow_8013E310(z, &D_801418F8_type6ABeam, 0x78, 0x78);
    Effect_DrawBolt_8006F2D4(from, &D_801418F8_type6ABeam, (u16)D_800EC410_game.frame);
}
