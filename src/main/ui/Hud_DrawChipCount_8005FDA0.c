#include "ctx.h"
#include "hud.h"
#include "game.h"

typedef struct Vec4h {
    s16 vx;                             // SVECTOR.vx
    s16 vy;                             // SVECTOR.vy
    s16 vz;                             // SVECTOR.vz
    s16 unk6;
} Vec4h;

typedef struct Unk800A5AF0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Unk800A5AF0;

extern HudPanels D_800F4E70_hudPanels;
extern u8 D_800F4E72_hudChipPending;
extern Game D_800EC410_game;
extern s8 D_800B02E0_itemCountDropY[];
extern Unk800A5AF0 D_800A5AF0_itemCountModelScale;
extern s32 D_800F4DE0_itemModel15;

extern void Sound_PlaySE_800878D0(s32);
extern void Hud_DrawDigit_8005F7A0(s32, s32, s32);
extern void func_800A3820(void *, s32, s32);
extern void Model_DrawScreen_800207D4(void *, void *, void *, void *);

// Counter of Game.energyChips (Item_Collect items 3/5 add 1/5; 100 gives a life), ticking up one per 3 frames from D_800F4E70_hudPanels.chipPending with SE 0x7A, plus the spinning model D_800F4DE0_itemModel15; returns 1 after 0x5B frames. Hud_DrawChipCounter_80095A04, Pause_Run.
s32 Hud_DrawChipCount_8005FDA0(void) {
    Vec4h pos;
    Vec4h sp18;
    Vec4h rot;
    Unk800A5AF0 scale;
    s32 timer;
    s32 sec;
    s32 tens;
    s32 now;
    s32 base;
    s32 y0;
    s32 y1;

    timer = D_800F4E70_hudPanels.chipTimer;
    if (D_800F4E70_hudPanels.chipPending != 0) {
        D_800F4E70_hudPanels.chipTickDelay--;
        if (D_800F4E70_hudPanels.chipTickDelay == 0) {
            D_800F4E70_hudPanels.chipTickDelay = 3;
            D_800F4E70_hudPanels.chipPending--;
            if (D_800F4E70_hudPanels.chipPending != 0) {
                Sound_PlaySE_800878D0(0x7A);
            }
        }
    }

    now = D_800EC410_game.energyChips;
    base = D_800F4E72_hudChipPending - 0x64;
    sec = (now - base) % 100;

    if (timer >= 0x5B) {
        return 1;
    }
    if (timer >= 0x51) {
        y0 = 0x1E - ((timer - 0x50) * 4);
        y1 = y0;
    } else if (timer >= 0xF) {
        y0 = 0x1E;
        y1 = y0;
    } else {
        y0 = D_800B02E0_itemCountDropY[timer + 2];
        y1 = D_800B02E0_itemCountDropY[timer];
    }

    tens = sec / 10;
    timer++;
    Hud_DrawDigit_8005F7A0(0xA6, y0 + 8, tens);
    Hud_DrawDigit_8005F7A0(0xBA, y1 + 8, sec - (tens * 10));

    func_800A3820(&pos, 0, 8);
    pos.vx = 0x96;
    pos.vy = y0 + 0x16;
    pos.vz = 0x148;
    func_800A3820(&rot, 0, 8);
    *(s32 *)0x1F8003C8 = 2;
    rot.vy = D_800EC410_game.frame << 5;
    sp18 = rot;
    scale = D_800A5AF0_itemCountModelScale;
    Model_DrawScreen_800207D4(&D_800F4DE0_itemModel15, &pos, &sp18, &scale);
    D_800F4E70_hudPanels.chipTimer = timer;
    return 0;
}
