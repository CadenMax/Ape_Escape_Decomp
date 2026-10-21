#include "ctx.h"

typedef struct AnimEntry {
    s16 icon;                           // index into D_8013F2CC_pocketIcons
    u16 vStep;                          // v distance between frames
    u16 frame;                          // current frame, wraps at frameCount
    s16 frameCount;                     // number of frames
    u16 timer;                          // frame timer: +1 per call, back to 0 once it exceeds delay
    s16 delay;                          // the frame advances when timer exceeds it (delay + 1 calls per frame)
    u16 baseV;                          // v of frame 0
} AnimEntry;

typedef struct AnimTarget {
    u8 unk0[0x14];
    s16 v;                              // texture v of the pocket icon record (D_8013F2CC_pocketIcons)
} AnimTarget;

extern AnimTarget D_8013F2CC_pocketIcons[];
extern AnimEntry D_8013F58C_iconAnims[];

// PocketDrawIcons passes 1; it is not read.
s32 CardMenu_PocketAnimateIcons_8013EB4C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_8013F58C_iconAnims[i].timer++;
        if ((s16) D_8013F58C_iconAnims[i].timer > D_8013F58C_iconAnims[i].delay) {
            D_8013F58C_iconAnims[i].timer = 0;
            D_8013F58C_iconAnims[i].frame++;
            if ((s16) D_8013F58C_iconAnims[i].frame >= D_8013F58C_iconAnims[i].frameCount) {
                D_8013F58C_iconAnims[i].frame = 0;
            }

            D_8013F2CC_pocketIcons[D_8013F58C_iconAnims[i].icon].v =
                D_8013F58C_iconAnims[i].baseV + D_8013F58C_iconAnims[i].vStep * D_8013F58C_iconAnims[i].frame;
        }
    }

    return 0;
}
