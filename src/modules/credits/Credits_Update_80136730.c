#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} P_TAG;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u32 mode;
    u32 code;
    u32 xy;
    u32 uv;
    u32 wh;
} SprPrim;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u32 code;
    u32 xy;
    u32 wh;
} TilePrim;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u32 mode;
} ModePrim;

typedef struct {
    u8 phase;                           // 2 at Credits_Init; 1 once the end of the staff text is above y 0x99: the scroll stops and the ending runs (endTimer, fadeOut)
    u8 pad1;
    u16 scroll;                         // text scroll: the first line is drawn at y 0xF0 - scroll; +1 per frame until phase 1
    s32 unk4;
    s32 pictureTimer;                   // frames until the next picture: reloaded 0x26C (docs/credits.md "cross-faded every 0x26C frames"), 0x3C at init, 0x249F00 after the last
    s32 padC;
    s32 pictureFade;                    // cross-fade counter: 0x10 when a picture changes, counted down to 0; sets the sprite brightness
    s32 nextPicture;                    // index of the next picture for Credits_LoadPicture_80136494 (0-5), +1 after each; 6 starts the last fade, 7 = done
    s32 pictureSlot;                    // VRAM slot 0/1 of the picture shown: toggled before each load, passed as LoadPicture slot, indexes D_80137988_pictureTpages / D_8013798C_pictureCluts
    s32 endTimer;                       // frames since phase 1: 0x21C starts fadeOut, 0x258 fades the BGM, 0x30D ends the module
    s32 fadeOut;                        // screen fade to black: 0x3C at endTimer 0x21C, counted down to 1; a subtractive full-screen tile of 0xFF - fadeOut*4
} Credits;

extern Game D_800EC410_game;
extern u8 D_80137990_staffText[];
extern Credits D_801380C0_creditsState;
extern u16 D_800AE9D0_rand1;
extern u16 D_80137988_pictureTpages[];
extern u16 D_8013798C_pictureCluts[];

extern void Credits_UpdateParticles_80136E7C(void);
extern void Credits_DrawMesh_801376EC(void);
extern void Credits_DrawSonyCaption_80136624(s16);
extern u8 *Credits_DrawLine_8013626C(u8 *, s32, s16, s32);
extern void Credits_LoadPicture_80136494(s32, s32);
extern void Sound_FadeOutBGM_800876E4(void);

#define RAND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

// Text bytes: a-z = 0x1A-0x5B (row = high nibble, column = low nibble - 0xA), 0xEF space, 0x0D line gap, 1 heading, 2 subheading, 3 the "Sony Computer Entertainment Inc." caption sprite (Credits_DrawSonyCaption), 0 end.
s32 Credits_Update_80136730(void) {
    u8 *s;
    s16 y;
    s32 kind;
    u8 *start;
    s32 n;
    SprPrim *p;
    P_TAG *ot;
    s32 t4;
    s32 t6;
    s32 c;
    s32 x;
    s32 m;
    u32 a2;

    Credits_UpdateParticles_80136E7C();
    Credits_DrawMesh_801376EC();
    s = D_80137990_staffText;
    y = 0xF0 - D_801380C0_creditsState.scroll;

    while (1) {
        if (*s == 0) {
            if (y < 0x99) {
                D_801380C0_creditsState.phase = 1;
            }
            break;
        }

        if (*s == 0xD) {
            y += 4;
            s++;
            continue;
        }

        kind = 0;

        if (*s == 1) {
            y += 0x10;
            kind = 1;
            s += kind;
        }

        if (*s == 2) {
            y += 8;
            kind = 2;
            s++;
        }

        if (*s == 3) {
            Credits_DrawSonyCaption_80136624(y);
            s++;
            continue;
        }

        start = s;
        x = 0x10;
        s = Credits_DrawLine_8013626C(start, x, y, kind);

        if (kind != 0) {
            n = 6;

            if (kind == 1) {
                n = 8;
            }

            for (; n > 0; n--) {
                Credits_DrawLine_8013626C(start, x + (((RAND() >> 8) * 5) >> 8) - 2, (s16)(y + (((RAND() >> 8) * 5) >> 8) - 2), kind | 8);
            }
        }

        y += 0x18;
        if (y >= 0x121) {
            break;
        }
    }

    if (--D_801380C0_creditsState.pictureTimer == 0) {
        D_801380C0_creditsState.pictureTimer = 0x26C;

        if (D_801380C0_creditsState.nextPicture == 6) {
            D_801380C0_creditsState.pictureFade = 0x10;
            D_801380C0_creditsState.pictureTimer = 0x249F00;
            D_801380C0_creditsState.nextPicture = 7;
        } else if (D_801380C0_creditsState.nextPicture < 6) {
            D_801380C0_creditsState.pictureSlot ^= 1;
            Credits_LoadPicture_80136494(D_801380C0_creditsState.nextPicture, D_801380C0_creditsState.pictureSlot);
            D_801380C0_creditsState.pictureFade = 0x10;
            D_801380C0_creditsState.nextPicture++;
        }
    }

    if (D_801380C0_creditsState.pictureFade != 0) {
        D_801380C0_creditsState.pictureFade--;
    }

    p = D_800EC410_game.prim;
    ot = (P_TAG *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    t6 = D_801380C0_creditsState.pictureSlot;
    t4 = D_801380C0_creditsState.pictureFade;
    if (t4 != 0 && D_801380C0_creditsState.nextPicture == 7) {
        c = t4 << 2;
        p->len = 5;
        p->mode = (D_80137988_pictureTpages[t6] & 0x9FF) | 0xE1000200;
        p->code = (c << 16) | (c << 8) | c | 0x66000000;
        p->xy = 0x7000B0;
        p->wh = 0x8000C0;
        p->uv = D_8013798C_pictureCluts[t6] << 16;
        p->addr = ot[2].addr;
        ot[2].addr = (u32)p;
        p++;
    } else if (t4 == 0) {
        if ((u32)(D_801380C0_creditsState.nextPicture - 1) < 6) {
            p->len = 5;
            p->mode = (D_80137988_pictureTpages[t6] & 0x9FF) | 0xE1000200;
            p->code = 0x65000000;
            p->xy = 0x7000B0;
            p->wh = 0x8000C0;
            p->uv = D_8013798C_pictureCluts[t6] << 16;
            p->addr = ot[2].addr;
            ot[2].addr = (u32)p;
            p++;
        }
    } else {
        a2 = (t4 << 3) ^ 0x7F;
        m = 2;

        if (D_801380C0_creditsState.nextPicture == 1) {
            m = 1;
        }
        while (m > 0) {
            s32 k = t6 << 1;
            t6 ^= 1;
            p->len = 5;
            p->mode = (*(u16 *)((u8 *)D_80137988_pictureTpages + k) & 0x9FF) | 0xE1000200;
            p->code = (a2 << 16) | (a2 << 8) | a2 | 0x66000000;
            a2 ^= 0x7F;
            p->xy = 0x7000B0;
            p->wh = 0x8000C0;
            m--;
            p->uv = *(u16 *)((u8 *)D_8013798C_pictureCluts + k) << 16;
            p->addr = ot[2].addr;
            ot[2].addr = (u32)p;
            p++;
        }

        ((TilePrim *)p)->len = 3;
        ((TilePrim *)p)->xy = 0x7000B0;
        ((TilePrim *)p)->wh = 0x8000C0;
        ((TilePrim *)p)->code = 0x61000000;
        ((TilePrim *)p)->addr = ot[2].addr;
        ot[2].addr = (u32)p;
        p = (SprPrim *)((TilePrim *)p + 1);
    }

    D_800EC410_game.prim = p;

    if (D_801380C0_creditsState.phase == 1) {
        if (++D_801380C0_creditsState.endTimer >= 0x30D) {
            return 1;
        }

        if (D_801380C0_creditsState.endTimer == 0x258) {
            Sound_FadeOutBGM_800876E4();
        }

        if (D_801380C0_creditsState.endTimer == 0x21C) {
            D_801380C0_creditsState.fadeOut = 0x3C;
        }

        if (D_801380C0_creditsState.fadeOut != 0) {
            TilePrim *q;
            P_TAG *o;
            s32 v;

            if (D_801380C0_creditsState.fadeOut >= 2) {
                D_801380C0_creditsState.fadeOut--;
            }

            q = D_800EC410_game.prim;
            v = 0xFF - D_801380C0_creditsState.fadeOut * 4;
            o = (P_TAG *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
            q->len = 3;
            q->code = (v << 16) | (v << 8) | v | 0x62000000;
            q->xy = 0;
            q->wh = 0x1000180;
            q->addr = o[1].addr;
            o[1].addr = (u32)q;
            q++;
            ((ModePrim *)q)->len = 1;
            ((ModePrim *)q)->mode = 0xE1000240;
            ((ModePrim *)q)->addr = o[1].addr;
            o[1].addr = (u32)q;
            q = (TilePrim *)((ModePrim *)q + 1);
            D_800EC410_game.prim = q;
        }

        return 0;
    }

    D_801380C0_creditsState.unk4++;
    D_801380C0_creditsState.scroll++;
    return 0;
}
