#include "ctx.h"
#include "card.h"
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
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4;

typedef struct {
    u16 clut;
    u8 u;
    u8 v;
} TexEnt;

typedef struct {
    u8 unk0[0xA];
    s16 lastStage;                      // CardMenu_SlotLastStage_801399FC(slot); -1 = empty slot
    u8 unkC[0x78 - 0xC];
} Entry;

extern Game D_800EC410_game;
extern TexEnt D_8013AFD4_fileScreenTex[];
extern CardFile D_800E1940_cardFile;
extern Entry D_8013B238_slotInfo[];
extern s16 D_8013AF7A_actionCursor;
extern s16 D_8013AF7C_choosingSlot;
extern s16 D_800E3946_cardSlot;
extern s16 D_8013B010_actionEnabled[];

extern void CardMenu_DrawActionList_8013FC5C(s32, s16 *);
extern void CardMenu_DrawEmptySlot_80140124(s32);
extern s32 CardMenu_DrawSlotInfo_80138DD8(s32, s32);
extern void CardMenu_DrawButtonHelp_801400A4(s32);
extern s32 CardMenu_DrawIcon_80139484(s32, s32, s32);
extern s32 CardMenu_DrawSlotCursor_80139588(s32, s32);
extern void CardMenu_DrawMainWindow_80139A54(s32);
extern void CardMenu_DrawBackground_80139A80(void);

#define P ((PolyFT4 *)D_800EC410_game.prim)

#define OTADD() { \
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot; \
        u32 t = getaddr24(ot); \
        setaddr24m(ot, (u32)D_800EC410_game.prim << 8); \
        setaddr24(D_800EC410_game.prim, t); \
    }

s32 CardMenu_DrawFileScreen_801388A4(void) {
    s32 i;

    CardMenu_DrawActionList_8013FC5C(D_8013AF7A_actionCursor, D_8013B010_actionEnabled);

    for (i = 0; i < 4; i++) {
        if (D_800E1940_cardFile.slot[i].room < 0) {
            CardMenu_DrawEmptySlot_80140124(i);
        } else {
            CardMenu_DrawSlotInfo_80138DD8(0, i);
        }
    }

    CardMenu_DrawButtonHelp_801400A4(D_8013AF7C_choosingSlot);
    CardMenu_DrawIcon_80139484(0, 0x19, 0x7C);
    CardMenu_DrawIcon_80139484(1, 0x2D, 0x7C);

    if (D_8013AF7C_choosingSlot == 1) {
        CardMenu_DrawIcon_80139484(2, 0x19, 0xAA);
        CardMenu_DrawIcon_80139484(3, 0x2D, 0xAA);
    } else {
        CardMenu_DrawIcon_80139484(4, 0x19, 0xAA);
        CardMenu_DrawIcon_80139484(5, 0x32, 0xAA);
    }

    ((Tpage *)D_800EC410_game.prim)->len = 1;
    ((Tpage *)D_800EC410_game.prim)->code = 0xE1000217;
    OTADD();
    D_800EC410_game.prim += sizeof(Tpage);

    if (D_8013AF7C_choosingSlot == 1) {
        CardMenu_DrawSlotCursor_80139588(0x60, D_800E3946_cardSlot * 48 + 0x18);
    }

    for (i = 0; i < 4; i++) {
        if (D_8013B238_slotInfo[i].lastStage >= 0 && D_800E1940_cardFile.slot[i].room >= 0) {
            P->len = 9;
            P->code = 0x2D;
            P->clut = D_8013AFD4_fileScreenTex[i + 0xB].clut;
            P->tpage = 0x87;
            P->x0 = 0x120;
            P->y0 = i * 48 + 0x20;
            P->x1 = 0x160;
            P->y1 = i * 48 + 0x20;
            P->x2 = 0x120;
            P->y2 = i * 48 + 0x40;
            P->x3 = 0x160;
            P->y3 = i * 48 + 0x40;
            P->u0 = D_8013AFD4_fileScreenTex[i + 0xB].u;
            P->v0 = D_8013AFD4_fileScreenTex[i + 0xB].v;
            P->u1 = D_8013AFD4_fileScreenTex[i + 0xB].u + 0x3F;
            P->v1 = D_8013AFD4_fileScreenTex[i + 0xB].v;
            P->u2 = D_8013AFD4_fileScreenTex[i + 0xB].u;
            P->v2 = D_8013AFD4_fileScreenTex[i + 0xB].v + 0x1F;
            P->u3 = D_8013AFD4_fileScreenTex[i + 0xB].u + 0x3F;
            P->v3 = D_8013AFD4_fileScreenTex[i + 0xB].v + 0x1F;
            OTADD();
            D_800EC410_game.prim += sizeof(PolyFT4);
        }
    }

    for (i = 0; i < 15; i++) {
        P->len = 9;
        P->code = 0x2D;
        P->clut = D_8013AFD4_fileScreenTex[2].clut;
        P->tpage = 8;
        P->x0 = 0x118;
        P->y0 = i * 16;
        P->x1 = 0x168;
        P->y1 = i * 16;
        P->x2 = 0x118;
        P->y2 = i * 16 + 0x10;
        P->x3 = 0x168;
        P->y3 = i * 16 + 0x10;
        P->u0 = D_8013AFD4_fileScreenTex[2].u;
        P->v0 = D_8013AFD4_fileScreenTex[2].v;
        P->u1 = D_8013AFD4_fileScreenTex[2].u + 0x4F;
        P->v1 = D_8013AFD4_fileScreenTex[2].v;
        P->u2 = D_8013AFD4_fileScreenTex[2].u;
        P->v2 = D_8013AFD4_fileScreenTex[2].v + 0xF;
        P->u3 = D_8013AFD4_fileScreenTex[2].u + 0x4F;
        P->v3 = D_8013AFD4_fileScreenTex[2].v + 0xF;
        OTADD();
        D_800EC410_game.prim += sizeof(PolyFT4);
    }

    CardMenu_DrawMainWindow_80139A54(0);
    CardMenu_DrawBackground_80139A80();
    return 0;
}
