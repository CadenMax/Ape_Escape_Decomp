#include "ctx.h"
#include "libgpu.h"
#include "ski.h"

extern s16 D_8015DA08_messageTimers[];
extern s16 D_80144E60_messageX[];
extern s16 D_80144E70_messageY[];
extern u8 *D_80155920_messageText[];
extern SkiBanner D_8013832C_bannerTable[];
extern SPRT D_80141D30_bannerSprites[];     // one per draw buffer; [1] is a copy of [0]
extern DR_MODE D_80140518_bannerDrawMode[];  // one per draw buffer; [1] is a copy of [0]

extern s16 D_801558C0_messageKey[];
extern u8 D_80137F24_propGlyphs[];
extern u8 D_80138024_propGlyphsExt[];
extern void SetSprt(SPRT *);
extern void SetSemiTrans(SPRT *, s32);
extern void SetShadeTex(SPRT *, s32);
extern void SetDrawMode(DR_MODE *, s32, s32, s32, s32);

void Ski_ShowMessage_80101A6C(s16 slot, u8 *msg, s16 time, s16 key) {
    SkiBanner *e;
    u16 spriteX;
    u16 spriteY;
    u16 spriteW;
    u16 spriteH;
    u16 spriteU;
    u16 tA;
    u16 tE;
    s16 i;
    s16 w;
    s16 flag;
    u8 c;

    if (slot >= 8) {
        return;
    }

    for (; slot < 8; slot += 2) {
        if (D_8015DA08_messageTimers[slot] == 0) {
            break;
        }

        if (key != 0 && D_801558C0_messageKey[slot] == key) {
            break;
        }
    }

    if (slot >= 8) {
        return;
    }

    if (time == 0) {
        for (; slot < 6; slot += 2) {
            D_8015DA08_messageTimers[slot] = D_8015DA08_messageTimers[slot + 2];
            D_80144E60_messageX[slot] = D_80144E60_messageX[slot + 2];
            D_80144E70_messageY[slot] = D_80144E70_messageY[slot + 2];
            D_80155920_messageText[slot] = D_80155920_messageText[slot + 2];
        }

        D_8015DA08_messageTimers[slot] = 0;
        return;
    }

    if (msg[0] == 0x1F) {
        e = &D_8013832C_bannerTable[msg[1]];
        D_80144E60_messageX[slot] = e->x;
        D_80144E70_messageY[slot] = e->y;

        if (slot == 0) {
            spriteX = e->x;
            spriteY = e->y;
            spriteW = e->w;
            spriteH = e->h;
            spriteU = e->u;
            tA = e->v;
            tE = e->clut;

            SetSprt(D_80141D30_bannerSprites);
            SetSemiTrans(D_80141D30_bannerSprites, 0);
            SetShadeTex(D_80141D30_bannerSprites, 1);

            D_80141D30_bannerSprites[0].r0 = 0x80;
            D_80141D30_bannerSprites[0].g0 = 0x80;
            D_80141D30_bannerSprites[0].b0 = 0x80;
            D_80141D30_bannerSprites[0].x0 = spriteX;
            D_80141D30_bannerSprites[0].y0 = spriteY;
            D_80141D30_bannerSprites[0].w = spriteW;
            D_80141D30_bannerSprites[0].h = spriteH;
            D_80141D30_bannerSprites[0].u0 = spriteU;
            D_80141D30_bannerSprites[0].v0 = tA;
            D_80141D30_bannerSprites[0].clut = tE;

            SetDrawMode(D_80140518_bannerDrawMode, 0, 0, e->tpage, 0);

            D_80141D30_bannerSprites[1] = D_80141D30_bannerSprites[0];
            D_80140518_bannerDrawMode[1] = D_80140518_bannerDrawMode[0];
        }
    } else {
        flag = 0;
        i = w = flag;

        if (msg[0] != 0) {
            do {
                c = msg[i];
                if (c >= 0x20) {
                    if (flag != 0) {
                        if (c < 0x30) {
                            w += 12;
                        } else if (c < 0x60) {
                            { s32 k = D_80137F24_propGlyphs[((msg[i] - 0x20) * 4) | 2]; w += 2; w += k; }
                        } else {
                            w += 2;
                            w += (s8)D_80138024_propGlyphsExt[(msg[i] - 0x60) * 8] + D_80138024_propGlyphsExt[(msg[i] - 0x60) * 8 + 4];
                        }
                    } else {
                        w += 8;
                    }
                }

                if (msg[i] == 0x18) {
                    flag ^= 1;
                }

                i++;
            } while (msg[i] != 0);
        }

        D_80144E60_messageX[slot] = 0xA0 - w / 2;
        D_80144E70_messageY[slot] = 0x70 - flag * 4;
    }

    D_80155920_messageText[slot] = msg;
    D_801558C0_messageKey[slot] = key;
    D_8015DA08_messageTimers[slot] = time;
}
