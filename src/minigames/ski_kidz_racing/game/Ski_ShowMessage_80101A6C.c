#include "ctx.h"
#include "libgpu.h"
#include "ski.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s16 D_801558C0_messageKey[8];

// Data other files use too (declared in their headers), defined in the file that owns it.
SkiBanner D_8013832C_bannerTable[] = {
    { 137, 112, 46, 32, 2, 166, 22, 0x7C5F }, { 149, 112, 22, 35, 50, 165, 22, 0x7C5F },
    { 144, 110, 32, 37, 42, 128, 22, 0x7C5F }, { 144, 110, 32, 37, 2, 128, 22, 0x7C5F },
    { 204, 208, 100, 32, 128, 224, 6, 0x7C5E },
};
DR_MODE D_80140518_bannerDrawMode[2] = { 0 };
SPRT D_80141D30_bannerSprites[2];
s16 D_80144E60_messageX[8];
s16 D_80144E70_messageY[8];
u8 *D_80155920_messageText[8];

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
