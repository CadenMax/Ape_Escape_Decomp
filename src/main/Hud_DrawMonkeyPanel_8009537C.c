#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    u8 padC[0x20 - 0xC];
    s32 unk20;
} UnkF4E70;

extern Game D_800EC410_game;
extern UnkF4E70 D_800F4E70_hudPanels;
extern void Hud_DrawMonkeyIcons_8005F310(s32, s32);

s32 Hud_DrawMonkeyPanel_8009537C(void) {
    s16 vol;
    s16 t;
    s32 w;

    if (D_800EC410_game.level == 0x1F) {
        return 0;
    }
    vol = 0;
    switch (D_800F4E70_hudPanels.unkA) {
    case 0:
        t = 0x28;
        D_800F4E70_hudPanels.unkA = 1;
        D_800F4E70_hudPanels.unk8 = t;
        vol = t;
        break;
    case 1:
        t = D_800F4E70_hudPanels.unk8 - 2;
        D_800F4E70_hudPanels.unk8 = t;
        if (t < 0) {
            D_800F4E70_hudPanels.unkA = 2;
            D_800F4E70_hudPanels.unk8 = 0x28;
        } else {
            vol = t;
        }
        break;
    case 2:
        D_800F4E70_hudPanels.unk8 -= 1;
        if (D_800F4E70_hudPanels.unk8 < 0) {
            D_800F4E70_hudPanels.unkA = 3;
            D_800F4E70_hudPanels.unk8 = 0x28;
        }
        break;
    case 3:
        t = D_800F4E70_hudPanels.unk8 - 2;
        D_800F4E70_hudPanels.unk8 = t;
        if (t < 0) {
            D_800F4E70_hudPanels.unkA = 4;
            vol = 0x28 - t;
            w = vol;
        } else {
            vol = 0x28 - t;
            w = vol;
        }
        if (w < 0) vol = 0;
        break;
    case 4:
        D_800F4E70_hudPanels.unk20 &= ~4;
        return 0;
    }
    if (D_800EC410_game.levelMonkeys > 0) {
        Hud_DrawMonkeyIcons_8005F310(0x136, vol + 0xD0);
    }
    return 0;
}
