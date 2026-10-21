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

typedef struct {
    u8 unk0[0xC];
    s32 gadgetsOwned;                   // copy of CardSlot.gadgetsOwned, one bit per gadget icon
    u8 monkeysLine[0x10];               // text 'caught/204' built by CardMenu_SetState_8013784C
    u8 coinsLine[0x10];                 // text 'n/60' built by CardMenu_SetState_8013784C
    u8 energyChipsText[0x10];           // 0x8C + two digits of the slot's energy chips
    u8 livesText[0x10];                 // 0x8C + two digits of the slot's lives - 1
    u8 pad50[0x20];
    u8 completionText[0x8];             // completion as 'dd.d%' or '100%'
} Entry;

typedef struct {
    u8 name[0x7A0];
} Save;

extern Game D_800EC410_game;
extern s16 D_8013AF86_infoPage;
extern Entry D_8013B238_slotInfo[];
extern s8 D_8013AF50_stageNameIndex[];
extern u8 D_8013AE10_stageNames[];
extern Save D_800E1AD8_cardSlotNames[];

extern s32 CardMenu_DrawIcon_80139484(s32, s32, s32);
extern void CardMenu_DrawText_80136000(u8 *, s32, s32, s32);
extern s32 CardMenu_SlotLastStage_801399FC(s32);
extern u8 *CardMenu_NthString_80136A88(u8 *, s32);
extern s32 CardMenu_TextWidth_80136120(u8 *);

s32 CardMenu_DrawSlotInfo_80138DD8(s32 single, s32 idx) {
    s32 x;
    s32 y;
    u8 *s;
    s32 mode;
    s32 w;

    if (single == 0) {
        x = 0x96;
        y = idx * 48 + 0x20;
    } else {
        x = 0x6E;
        y = 0x50;
    }

    mode = D_8013AF86_infoPage;
    if (mode == 1) {
        CardMenu_DrawIcon_80139484(0x11, x - 0x24, y);
        CardMenu_DrawIcon_80139484(0x10, x - 0x24, y + 0x10);
        ((Tpage *)D_800EC410_game.prim)->len = mode;
        ((Tpage *)D_800EC410_game.prim)->code = 0xE1000208;
        {
            Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
            u32 t = getaddr24(ot);
            setaddr24m(ot, (u32)D_800EC410_game.prim << 8);
            setaddr24(D_800EC410_game.prim, t);
        }

        D_800EC410_game.prim += sizeof(Tpage);
        CardMenu_DrawText_80136000(D_8013B238_slotInfo[idx].monkeysLine, x + 0x1E, y, 1);
        CardMenu_DrawText_80136000(D_8013B238_slotInfo[idx].coinsLine, x + 0x1E, y + 0x10, 1);
    } else if (mode == 2) {
        CardMenu_DrawIcon_80139484(0xF, x - 0x24, y + 0x10);
        CardMenu_DrawIcon_80139484(0x12, x + 0x34, y + 0x10);

        if (D_8013B238_slotInfo[idx].gadgetsOwned & 1) {
            CardMenu_DrawIcon_80139484(8, x - 0x24, y);
        }

        if (D_8013B238_slotInfo[idx].gadgetsOwned & 2) {
            CardMenu_DrawIcon_80139484(7, x - 0x12, y);
        }

        if (D_8013B238_slotInfo[idx].gadgetsOwned & 4) {
            CardMenu_DrawIcon_80139484(0xC, x, y);
        }

        if (D_8013B238_slotInfo[idx].gadgetsOwned & 8) {
            CardMenu_DrawIcon_80139484(0xB, x + 0x12, y);
        }

        if (D_8013B238_slotInfo[idx].gadgetsOwned & 0x10) {
            CardMenu_DrawIcon_80139484(9, x + 0x24, y);
        }

        if (D_8013B238_slotInfo[idx].gadgetsOwned & 0x40) {
            CardMenu_DrawIcon_80139484(0xE, x + 0x36, y);
        }

        if (D_8013B238_slotInfo[idx].gadgetsOwned & 0x80) {
            CardMenu_DrawIcon_80139484(0xD, x + 0x48, y);
        }

        if (D_8013B238_slotInfo[idx].gadgetsOwned & 0x20) {
            CardMenu_DrawIcon_80139484(0xA, x + 0x5A, y);
        }

        ((Tpage *)D_800EC410_game.prim)->len = 1;
        ((Tpage *)D_800EC410_game.prim)->code = 0xE1000208;
        {
            Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
            u32 t = getaddr24(ot);
            setaddr24m(ot, (u32)D_800EC410_game.prim << 8);
            setaddr24(D_800EC410_game.prim, t);
        }

        D_800EC410_game.prim += sizeof(Tpage);
        CardMenu_DrawText_80136000(D_8013B238_slotInfo[idx].energyChipsText, x + 0x48, y + 0x10, 1);
        CardMenu_DrawText_80136000(D_8013B238_slotInfo[idx].livesText, x - 0x10, y + 0x10, 1);
    } else {
        s = CardMenu_NthString_80136A88(D_8013AE10_stageNames, D_8013AF50_stageNameIndex[CardMenu_SlotLastStage_801399FC(idx)]);
        CardMenu_DrawText_80136000(D_800E1AD8_cardSlotNames[idx].name, x - 0x2E, y, 1);
        CardMenu_DrawText_80136000(s, x - 0x1E, y + 0x10, 0);
        w = CardMenu_TextWidth_80136120(D_8013B238_slotInfo[idx].completionText) - 0x7E;
        CardMenu_DrawText_80136000(D_8013B238_slotInfo[idx].completionText, x - w, y, 0);
    }

    return 0;
}
