#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 code;
} Tpage;

extern Game D_800EC410_game;
extern s32 D_8013FB50_pocketMenuCursor;
extern u8 D_8013FB54_pocketMenuEnabled[];
extern s16 D_8013AF8E_fadeState;
extern s32 D_800E5548_padRepeat;

extern void CardMenu_PocketDrawMenu_8013FE14(s32, u8 *);
extern void CardMenu_DrawIcon_80139484(s32, s32, s32);
extern void func_8013FA28(s32);
extern void CardMenu_DrawMainWindow_80139A54(s32);
extern void CardMenu_DrawBackground_80139A80(void);
extern void Sound_PlaySE_800878D0(s32);
extern s32 CardMenu_ConfirmPressed_8013A418(void);

s32 CardMenu_PocketMenuUpdate_8013F838(void) {
    CardMenu_PocketDrawMenu_8013FE14(D_8013FB50_pocketMenuCursor, D_8013FB54_pocketMenuEnabled);
    CardMenu_DrawIcon_80139484(0, 0xFE, 0xD8);
    CardMenu_DrawIcon_80139484(1, 0x112, 0xD8);
    ((Tpage *)D_800EC410_game.prim)->len = 1;
    ((Tpage *)D_800EC410_game.prim)->code = 0xE1000217;
    {
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24m(ot, (u32)D_800EC410_game.prim << 8);
        setaddr24(D_800EC410_game.prim, t);
    }

    D_800EC410_game.prim += sizeof(Tpage);
    func_8013FA28(D_8013FB50_pocketMenuCursor - 2);
    CardMenu_DrawMainWindow_80139A54(4);
    CardMenu_DrawBackground_80139A80();

    if (D_8013AF8E_fadeState != 1) {
        return 0;
    }

    if (D_800E5548_padRepeat == 0x1000) {
        Sound_PlaySE_800878D0(0);
        D_8013FB50_pocketMenuCursor -= 1;
        if (D_8013FB50_pocketMenuCursor < 2) {
            D_8013FB50_pocketMenuCursor = 4;
        }
    }

    if (D_800E5548_padRepeat == 0x4000) {
        Sound_PlaySE_800878D0(0);
        D_8013FB50_pocketMenuCursor += 1;
        if (D_8013FB50_pocketMenuCursor >= 5) {
            D_8013FB50_pocketMenuCursor = 2;
        }
    }

    if (CardMenu_ConfirmPressed_8013A418() != 0) {
        switch (D_8013FB50_pocketMenuCursor) {
        case 2:
            Sound_PlaySE_800878D0(3);
            return -1;
        case 3:
            Sound_PlaySE_800878D0(3);
            return 1;
        case 4:
            Sound_PlaySE_800878D0(3);
            return 2;
        }
    }

    return 0;
}
