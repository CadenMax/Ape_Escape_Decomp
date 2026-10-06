#include "ctx.h"
#include "mini2_sprt.h"

typedef struct {
    s16 tpage;                          // tpage (TIM tpage | D_8012ECA4_texTpageBits[i]); passed to SetDrawMode
    u16 clut;                           // clut id of the TIM (D_800BCE54_timClut)
    s16 imageW;                         // TIM image width in VRAM units (D_800BCE62_timImageW)
    u16 imageH;                         // TIM image height (D_800BCE56_timImageH)
    s16 uv0;                            // u | v << 8 of the image corner (D_800BCE78_timUv0)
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
    u16 id;                             // boxer id at this ladder place
    u16 win;                            // wins
    u16 lose;                           // losses
    u16 kos;                            // KOs (the player's place gets D_800BCF2E_championKOs)
} Row;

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

extern s32 D_800BCE4C_hudOt;
extern s16 D_800BCE94_bufIdx;
extern s16 D_800BCE16_sceneTimer;
extern u16 D_800BCDFC_frameCount;
extern s16 D_800BCE04_gameFlags;
extern s32 D_800BCE1C_padHeld;
extern s16 D_800BCEBE_bgmIndex;
extern s16 D_800BCEC8_bgmVolume;
extern s32 D_800BCE88_padPressed;
extern u8 D_801473D0_hudOts[];
extern Menu D_8012F140_ladderWinLossText[];
extern Menu D_8012F160_ladderKoText[];
extern Row D_80147770_ladder[];
extern Cell D_8012CF84_ladderPlaceSprites[];
extern s32 D_8012CFE4_ladderRowColors[];
extern TexS D_80135FD0_ladderTex;
extern void Boxing_ClearOTs_80117EC4(void);
extern void func_8011964C(s32);
extern s32 func_801196E4(s32);
extern void func_801209D8(s32);
extern void Boxing_PlayBgm_8011187C(s32);
extern void Boxing_FadeOutBgm_801121B4(s32);
extern void Boxing_BeginFrame_801135E8(s32);
extern void Boxing_DrawSprite_80101F00(s32, s32, s32, s32);
extern void Boxing_DrawBackdrop_8010CCCC(void);
extern void Boxing_PrintText_80104BA4(Menu *);
extern void Boxing_PrintBoxerName_80104BE4(s32, s32, s32);
extern void Boxing_PlaySE_80112038(s32);

s32 Boxing_LadderScreen_8010EFBC(s16 sel) {
    Menu *m1;
    Menu *m2;
    Row *r;
    Cell *c;
    s16 i;
    s16 y;
    u16 n;
    Tile *t;
    TexS *tx;
    s16 y2;

    Boxing_ClearOTs_80117EC4();
    D_800BCE4C_hudOt = (s32)D_801473D0_hudOts;
    D_800BCE94_bufIdx = 0;
    D_800BCE16_sceneTimer = 0;
    D_800BCDFC_frameCount = 0;
    D_800BCE04_gameFlags = 0x100;
    func_8011964C(1);
    D_800BCE1C_padHeld = -1;
    func_801196E4(0);
    func_801209D8(0);
    m1 = D_8012F140_ladderWinLossText;
loop:
    {
        if (D_800BCEBE_bgmIndex != 1 || D_800BCEC8_bgmVolume == 0) {
            if (D_800BCEBE_bgmIndex < 0 || D_800BCEC8_bgmVolume == 0) {
                Boxing_PlayBgm_8011187C(1);
            } else {
                Boxing_FadeOutBgm_801121B4(0x32);
            }
        }
        // do/while(0) around the frame body: its loop weighting swaps the s5/s6 allocation; needed for the byte match
        do {
            Boxing_BeginFrame_801135E8(1);
            D_800BCDFC_frameCount++;
            Boxing_DrawSprite_80101F00(D_800BCE4C_hudOt, 8, 0x10, 0x14);
            Boxing_DrawBackdrop_8010CCCC();
            m2 = D_8012F160_ladderKoText;
            for (i = 0; i < 6; i++) {
                n = D_80147770_ladder[i].id;
                r = &D_80147770_ladder[i];
                m2->unk8 = i * 30 + 0x3E;
                m1->unkA = i * 30 + 0x3E;
                D_800BCE24_primCursor->code = 0x65;
                D_800BCE24_primCursor->len = 4;
                c = &D_8012CF84_ladderPlaceSprites[i];
                D_800BCE24_primCursor->x0 = c->x;
                y = i * 30 + 0x38;
                D_800BCE24_primCursor->y0 = y + c->y;
                D_800BCE24_primCursor->w = c->w;
                D_800BCE24_primCursor->h = c->h;
                D_800BCE24_primCursor->u0 = (D_80135FD0_ladderTex.uv0 & 0xFF) + c->u;
                D_800BCE24_primCursor->v0 = c->v + (D_80135FD0_ladderTex.uv0 >> 8);
                D_800BCE24_primCursor->clut = D_80135FD0_ladderTex.clut + c->clutOfs;
                func_8011C3C8(D_800BCE4C_hudOt + 0x34, D_800BCE24_primCursor);
                D_800BCE24_primCursor++;
                func_8011C468(D_800BCE24_primCursor, 0, 0, D_80135FD0_ladderTex.tpage, 0);
                func_8011C3C8(D_800BCE4C_hudOt + 0x34, D_800BCE24_primCursor);
                m1->var1 = r->win + 0x30;
                m1->var2 = r->lose + 0x30;
                D_800BCE24_primCursor = (Sprt *)((u8 *)D_800BCE24_primCursor + 0xC);
                m2->var1 = r->kos + 0x30;
                Boxing_PrintText_80104BA4(m1);
                Boxing_PrintText_80104BA4(m2);
                y2 = y;
                if (sel != i || !(D_800BCDFC_frameCount & 8)) {
                    Boxing_PrintBoxerName_80104BE4(0x3C, (s16)y + 7, (s16)n);
                }
                { s32 *cr; t = (Tile *)D_8012CFE4_ladderRowColors; cr = i + (s32 *)t; ((Tile *)D_800BCE24_primCursor)->rgbc = *cr; t = 0; }
                ((Tile *)D_800BCE24_primCursor)->len = 3;
                ((Tile *)D_800BCE24_primCursor)->x = 0xC;
                ((Tile *)D_800BCE24_primCursor)->y = y2 + 3;
                ((Tile *)D_800BCE24_primCursor)->w = 0x120;
                ((Tile *)D_800BCE24_primCursor)->h = 0x16;
                func_8011C3C8(D_800BCE4C_hudOt + 0x34, D_800BCE24_primCursor);
                D_800BCE24_primCursor = (Sprt *)((u8 *)D_800BCE24_primCursor + 0x10);
            }
        } while (0);
    }
    if (!(D_800BCE88_padPressed & 0x860)) goto loop;
    func_801196E4(0);
    func_801209D8(0);
    Boxing_PlaySE_80112038(0);
    return 0;
}
