#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Sprite {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u8 padC[0x78 - 0xC];
} Sprite;

extern Sprite D_801418F8;
extern Game D_800EC410_game;

extern void ZakoAI_Type6A_AimBeam_8013E3B4(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void ZakoAI_Type6A_BeamGlow_8013E310(Zako *, Sprite *, s32, s32);
extern void Effect_DrawBolt_8006F2D4(void *, Sprite *, u16);

void ZakoAI_Type6A_UpdateBeam_8013E49C(Zako *arg0, void *arg1) {
    if (arg0->animFrame == ((AnimEntry *)arg0->animTable)[arg0->anim].unk2) {
        D_801418F8.unk0 += D_801418F8.unk6;
        D_801418F8.unk0 += D_801418F8.unk8;
        D_801418F8.unk0 += D_801418F8.unkA;
    } else {
        ZakoAI_Type6A_AimBeam_8013E3B4(arg0);
    }
    if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
        arg0->state = 2;
        arg0->flags.w |= 1;
    }
    ZakoAI_Type6A_BeamGlow_8013E310(arg0, &D_801418F8, 0x78, 0x78);
    Effect_DrawBolt_8006F2D4(arg1, &D_801418F8, (u16)D_800EC410_game.frame);
}
