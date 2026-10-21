#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
} PolyG4;

typedef struct {
    u8 pad0[0x1C];
    u16 radarStats;                     // level*1000 + speed*100 + attack*10 + alert
    u8 pad1E[0x5E - 0x1E];
    u8 radarName[0xC];                  // MonParams.radarName: drawn centred at y 0x50
    u8 radarText[0x10];                 // MonParams.radarText: drawn centred at y 0xD8
} Obj;

typedef struct {
    s16 active;
    u16 id;
    Obj *ptr;
} Slot;

typedef struct {
    s16 x;
    s16 y;
    u8 text[0x20];
} Label;

extern s16 D_801391B0_cursor;
extern Slot D_80139368_monkeyList[];
extern Label D_80138EF0_statLabels[];
extern u8 D_801391E0_digitGlyphs[];
extern Game D_800EC410_game;
extern PolyG4 *D_800EC414_gamePrim;
extern s32 D_80139330_statGlow;
extern s32 D_80139334_statGlowDir;

extern s32 MonkeyBook_TextWidth_80136120(void *);
extern void MonkeyBook_DrawText_80136000(void *, s32, s32, s32);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

s32 MonkeyBook_DrawMonkeyStats_80138428(void) {
    Obj *obj;
    s32 v;
    s32 k;
    u8 s[2];
    PolyG4 *p;
    s32 i;
    s32 j;
    s32 n;
    s32 c;
    s32 c2;

    obj = D_80139368_monkeyList[D_801391B0_cursor].ptr;
    v = (s16)obj->radarStats;
    k = v / 1000;
    MonkeyBook_DrawText_80136000(obj->radarName, 0x10B - MonkeyBook_TextWidth_80136120(obj->radarName) / 2, 0x50, 0);
    MonkeyBook_DrawText_80136000(obj->radarText, 0xC6 - MonkeyBook_TextWidth_80136120(obj->radarText) / 2, 0xD8, 0);
    MonkeyBook_DrawText_80136000(D_80138EF0_statLabels[0].text, D_80138EF0_statLabels[0].x, D_80138EF0_statLabels[0].y, 0);
    MonkeyBook_DrawText_80136000(D_80138EF0_statLabels[1].text, D_80138EF0_statLabels[1].x, D_80138EF0_statLabels[1].y, 0);
    MonkeyBook_DrawText_80136000(D_80138EF0_statLabels[2].text, D_80138EF0_statLabels[2].x, D_80138EF0_statLabels[2].y, 0);
    MonkeyBook_DrawText_80136000(D_80138EF0_statLabels[3].text, D_80138EF0_statLabels[3].x, D_80138EF0_statLabels[3].y, 0);
    s[0] = D_801391E0_digitGlyphs[k];
    s[1] = 0;
    MonkeyBook_DrawText_80136000(s, 0x150, 0x74, 0);
    p = D_800EC414_gamePrim;

    if (D_80139334_statGlowDir == 1) {
        D_80139330_statGlow += 4;
        if (D_80139330_statGlow > 0xD0) {
            D_80139334_statGlowDir = -1;
        }
    } else {
        D_80139330_statGlow -= 4;
        if (D_80139330_statGlow < 0) {
            D_80139334_statGlowDir = 1;
        }
    }

    for (i = 0; i < 3; i++) {
        if (i == 2) {
            n = v % 10;
        } else if (i == 1) {
            n = v % 100 / 10;
        } else {
            n = v % 1000 / 100;
        }

        for (j = 0; j < 5; j++) {
            *((u8 *)p + 3) = 8;
            p->code = 0x38;

            if (j >= n) {
                c = 0;
                c2 = 0;
            } else {
                c = 0xF0 - D_80139330_statGlow;
                c2 = D_80139330_statGlow + 0x20;
            }

            if (i == 0) {
                p->r0 = 0; p->g0 = 0; p->b0 = c;
                p->r1 = 0; p->g1 = 0; p->b1 = c;
                p->r2 = 0; p->g2 = 0; p->b2 = c2;
                p->r3 = 0; p->g3 = 0; p->b3 = c2;
            } else if (i == 1) {
                p->r0 = c; p->g0 = 0; p->b0 = 0;
                p->r1 = c; p->g1 = 0; p->b1 = 0;
                p->r2 = c2; p->g2 = 0; p->b2 = 0;
                p->r3 = c2; p->g3 = 0; p->b3 = 0;
            } else {
                p->r0 = c; p->g0 = c; p->b0 = 0;
                p->r1 = c; p->g1 = c; p->b1 = 0;
                p->r2 = c2; p->g2 = c2; p->b2 = 0;
                p->r3 = c2; p->g3 = c2; p->b3 = 0;
            }

            p->x0 = j * 12 + 0x120;
            p->y0 = i * 16 + 0x8D;
            p->x1 = j * 12 + 0x128;
            p->y1 = i * 16 + 0x8D;
            p->x2 = j * 12 + 0x120;
            p->y2 = i * 16 + 0x9C;
            p->x3 = j * 12 + 0x128;
            p->y3 = i * 16 + 0x9C;
            addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
            p++;
        }
    }

    D_800EC414_gamePrim = p;
    return 0;
}
