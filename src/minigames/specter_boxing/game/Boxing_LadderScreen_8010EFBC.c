// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Boxing_PrintBoxerName_80104BE4
#define DECLARES_SetDrawMode
#include "ctx.h"
#include "libgpu.h"
#include "mini2_sprt.h"
#include "padbuttons.h"
#include "libetc.h"

// Declared as taking x, y and id as s32 (the definition takes them as s16): the shipped code in this file needs it.
void Boxing_PrintBoxerName_80104BE4(s32 x, s32 y, s32 id);

// Declared as unprototyped (no argument conversions) (Sony's declaration in libgpu.h: void SetDrawMode(DR_MODE *p, int
// dfe, int dtd, int tpage, RECT *tw)): the shipped code in this file needs it.
extern void SetDrawMode();

typedef struct {
    s16 tpage;                          // tpage (TIM tpage | D_8012ECA4_texTpageBits[i]); passed to SetDrawMode
    u16 clut;                           // clut id of the TIM (D_80135D58_timClut)
    s16 imageW;                         // TIM image width in VRAM units (D_80135D66_timImageW)
    u16 imageH;                         // TIM image height (D_80135D5A_timImageH)
    s16 uv0;                            // u | v << 8 of the image corner (D_80135D7C_timUv0)
    u8 padA[6];
} TexS;

typedef struct {
    u16 x;                              // sprite x
    u16 y;                              // y offset added to the row y
    u8 u;                               // u offset added to the ladder texture u
    u8 pad5;
    u8 v;                               // v offset added to the texture v
    u8 pad7;
    u16 w;                              // sprite width
    u16 h;                              // sprite height
    u16 clutOfs;                        // added to the ladder texture clut
    u16 padE;
} Cell;

typedef struct {
    u16 unk0;
    s16 var1;                           // first variable slot (FF41): wins digit in D_8012F140_ladderWinLossText, KO digit in D_8012F160_ladderKoText
    s16 var2;                           // second variable slot (FF42): losses digit in D_8012F140_ladderWinLossText
    u16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[0x14];
} Menu;

typedef struct {
    u8 tag[3];
    u8 len;
    s32 rgbc;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Tile;

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
Menu D_8012F140_ladderWinLossText[] = {
    {
        0xFF52, 0, 0, 0xFF00, 168, 0,
        { 65, 255, 19, 255, 87, 0, 32, 0, 16, 255, 66, 255, 19, 255, 76, 0, 255, 255, 0, 0 },
    },
};
extern Menu D_8012F160_ladderKoText[];
Cell D_8012CF84_ladderPlaceSprites[] = {
    { 20, 1, 32, 0, 32, 0, 24, 24, 0, 0 }, { 16, 6, 0, 0, 0, 0, 32, 16, 1, 0 },
    { 16, 6, 0, 0, 16, 0, 32, 16, 1, 0 }, { 16, 6, 0, 0, 32, 0, 32, 16, 1, 0 },
    { 16, 6, 32, 0, 0, 0, 32, 16, 1, 0 }, { 16, 6, 32, 0, 16, 0, 32, 16, 1, 0 },
};
s32 D_8012CFE4_ladderRowColors[] = { 1645746392, 1647843480, 1649940600, 1652037720, 1654134840, 1656231960 };
extern TexS D_80135FD0_ladderTex; // D_80135EA0_textures[19]

s32 Boxing_LadderScreen_8010EFBC(s16 sel) {
    Menu *m1;
    Menu *m2;
    BoxingLadderSlot *r;
    Cell *c;
    s16 i;
    s16 y;
    u16 n;
    Tile *t;
    s16 y2;

    Boxing_ClearOTs_80117EC4();
    D_80135D50_hudOt = D_801473D0_hudOts[0];
    D_80135D98_bufIdx = 0;
    D_80135D1A_sceneTimer = 0;
    D_80135D00_frameCount = 0;
    D_80135D08_gameFlags = BOXING_PHASE_MENU;
    SetDispMask(1);
    D_80135D20_padHeld = -1;
    DrawSync(0);
    VSync(0);
    m1 = D_8012F140_ladderWinLossText;
loop:
    {
        if (D_80135DC2_bgmIndex != 1 || D_80135DCC_bgmVolume == 0) {
            if (D_80135DC2_bgmIndex < 0 || D_80135DCC_bgmVolume == 0) {
                Boxing_PlayBgm_8011187C(1);
            } else {
                Boxing_FadeOutBgm_801121B4(0x32);
            }
        }

        // do/while(0) around the frame body: its loop weighting swaps the s5/s6 allocation; needed for the byte match
        do {
            Boxing_BeginFrame_801135E8(1);
            D_80135D00_frameCount++;
            Boxing_DrawSprite_80101F00(D_80135D50_hudOt, 8, 0x10, 0x14);
            Boxing_DrawBackdrop_8010CCCC();
            m2 = D_8012F160_ladderKoText;

            for (i = 0; i < 6; i++) {
                n = D_80147770_ladder[i].id;
                r = &D_80147770_ladder[i];
                m2->unk8 = i * 30 + 0x3E;
                m1->unkA = i * 30 + 0x3E;
                D_80135D28_primCursor->code = (GPU_CODE_SPRT | GPU_CODE_SHADE_TEX);
                setlen(D_80135D28_primCursor, 4);
                c = &D_8012CF84_ladderPlaceSprites[i];
                D_80135D28_primCursor->x0 = c->x;
                y = i * 30 + 0x38;
                D_80135D28_primCursor->y0 = y + c->y;
                D_80135D28_primCursor->w = c->w;
                D_80135D28_primCursor->h = c->h;
                D_80135D28_primCursor->u0 = (D_80135FD0_ladderTex.uv0 & 0xFF) + c->u;
                D_80135D28_primCursor->v0 = c->v + (D_80135FD0_ladderTex.uv0 >> 8);
                D_80135D28_primCursor->clut = D_80135FD0_ladderTex.clut + c->clutOfs;
                AddPrim(D_80135D50_hudOt + 0xD, D_80135D28_primCursor);
                D_80135D28_primCursor++;
                SetDrawMode(D_80135D28_primCursor, 0, 0, D_80135FD0_ladderTex.tpage, 0);
                AddPrim(D_80135D50_hudOt + 0xD, D_80135D28_primCursor);
                m1->var1 = r->win + 0x30;
                m1->var2 = r->lose + 0x30;
                D_80135D28_primCursor = (SPRT *)((DR_MODE *)D_80135D28_primCursor + 1);
                m2->var1 = r->kos + 0x30;
                Boxing_PrintText_80104BA4(m1);
                Boxing_PrintText_80104BA4(m2);
                y2 = y;

                if (sel != i || !(D_80135D00_frameCount & 8)) {
                    Boxing_PrintBoxerName_80104BE4(0x3C, y + 7, (s16)n);
                }

                { s32 *cr; t = (Tile *)D_8012CFE4_ladderRowColors; cr = i + (s32 *)t; ((Tile *)D_80135D28_primCursor)->rgbc = *cr; t = 0; }
                setlen(D_80135D28_primCursor, 3);
                ((Tile *)D_80135D28_primCursor)->x = 0xC;
                ((Tile *)D_80135D28_primCursor)->y = y2 + 3;
                ((Tile *)D_80135D28_primCursor)->w = 0x120;
                ((Tile *)D_80135D28_primCursor)->h = 0x16;
                AddPrim(D_80135D50_hudOt + 0xD, D_80135D28_primCursor);
                D_80135D28_primCursor = (SPRT *)((u8 *)D_80135D28_primCursor + sizeof(Tile));
            }
        } while (0);
    }

    // goto rather than a do/while: a real loop's notes reallocate the frame body's registers; needed for the byte match
    if (!(D_80135D8C_padPressed & (PAD_CIRCLE | PAD_CROSS | PAD_START))) goto loop;
    DrawSync(0);
    VSync(0);
    Boxing_PlaySE_80112038(0);
    return 0;
}
