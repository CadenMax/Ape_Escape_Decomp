#include "ctx.h"

extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Effect_SpawnDebris_80071180(void *arg0, s32 arg1);

// Break effect: 0x109 plus Effect_SpawnDebris_80071180, then by variant 0 effects 0x105/0x103 with SE 0x4B/0x5F, 1 SE 0x4D/0x5F, 2 SE 0xB9. Callers: Breakable_Update_800914CC (variants 1/2) and stage-module break mechanisms (Great Wall, Tranquil Temple, Dark Ruins, Frozen Ocean incl. its SpinBar, Specter Land room 47; all variant 1); no caller passes variant 0.
void Effect_Break_8006AAC0(void *pos, s32 model, s32 variant) {
    Effect_Spawn_80069918(0x109, pos);
    Effect_SpawnDebris_80071180(pos, model);

    switch (variant) {
    case 0:
    default:
        Effect_Spawn_80069918(0x105, pos);
        Effect_Spawn_80069918(0x103, pos);
        Sound_PlaySE_800878D0(0x4B);
        Sound_PlaySE_800878D0(0x5F);
        break;
    case 1:
        Sound_PlaySE_800878D0(0x4D);
        Sound_PlaySE_800878D0(0x5F);
        break;
    case 2:
        Sound_PlaySE_800878D0(0xB9);
        break;
    }
}
