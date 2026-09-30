#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[6];
    u16 unkC;
    s16 unkE;
    s16 unk10;
    u8 pad12[0x20 - 0x12];
    s32 unk20;
} UnkF4E70;

extern Game D_800EC410_game;
extern UnkF4E70 D_800F4E70_hudPanels;
extern void Hud_DrawDigit_8005F7A0(s32, s32, s32);
extern void Hud_DrawNumber_8005F8AC(s32, s32, s32);
extern void Hud_DrawLivesIcon_8005F62C(s32, s32);

s32 Hud_DrawLivesPanel_80095770(void) {
    s16 vol;
    s16 t;
    s32 w;
    s32 t2;
    s32 f;
    s16 pitch;
    s32 lim;
    s32 base;
    s16 n;
    UnkF4E70 *p;

    vol = 0;
    switch (D_800F4E70_hudPanels.unkE) {
    case 0:
        t = 0x28;
        D_800F4E70_hudPanels.unkE = 1;
        D_800F4E70_hudPanels.unkC = t;
        vol = t;
        break;
    case 1:
        t = D_800F4E70_hudPanels.unkC - 2;
        D_800F4E70_hudPanels.unkC = t;
        if (t < 0) {
            D_800F4E70_hudPanels.unkE = 2;
            D_800F4E70_hudPanels.unkC = 0x28;
        } else {
            vol = t;
        }
        break;
    case 2:
        D_800F4E70_hudPanels.unkC -= 1;
        if ((s16)D_800F4E70_hudPanels.unkC < 0) {
            D_800F4E70_hudPanels.unkE = 3;
            D_800F4E70_hudPanels.unkC = 0x28;
        }
        break;
    case 3:
        t2 = D_800F4E70_hudPanels.unkC - 2;
        D_800F4E70_hudPanels.unkC = t2;
        if ((s16)t2 < 0) {
            D_800F4E70_hudPanels.unkE = 4;
        }
        w = 0x28 - t2;
        vol = w;
        if ((s16)w < 0) {
            vol = 0;
        }
        break;
    case 4:
        D_800F4E70_hudPanels.unk20 &= ~8;
        return 0;
    }
    Hud_DrawDigit_8005F7A0(0x34, vol + 0xD8, -1);
    f = 1;
    pitch = vol + 0xD8;
    base = D_800EC410_game.lives;
    lim = base - 1;
    if (D_800F4E70_hudPanels.unk10 != 0) {
        D_800F4E70_hudPanels.unk10--;
        lim = base - 2;
        if (D_800F4E70_hudPanels.unk10 < 9) {
            pitch = vol + 0xD7;
            n = f;
            pitch += (D_800F4E70_hudPanels.unk10 & n) << n;
            lim = base - 1;
        } else if (D_800F4E70_hudPanels.unk10 < 0x1A) {
            f = D_800F4E70_hudPanels.unk10 & 2;
        }
    }
    if (f) {
        Hud_DrawNumber_8005F8AC(0x4C, pitch, lim);
    }
    Hud_DrawLivesIcon_8005F62C(0x14, vol + 0xD0);
    p = &D_800F4E70_hudPanels;
    if (vol < 0x1C) {
        p->unk4 = vol - 0x1C;
    } else {
        p->unk4 = 0;
    }
    return 0;
}
