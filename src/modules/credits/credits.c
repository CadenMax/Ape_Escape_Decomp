// credits.c: the credits (modes 0x1D/0x1E), 0x80136000-0x80137824, Credits_Main_80136000 ..
// Credits_DrawMesh_801376EC in address order (11 functions). One of the developers' original files, recovered from
// the link layout: it opens the module, at its load address; it runs to the end of the module's code, where the
// data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 2 of its function starts could
// begin an object unseen (16-aligned, no padding before them); none of them shows anything either way, so it is one
// file as far as the layout shows. The file name is ours: no string in the module names a source file. It builds in
// 3 parts (docs/build.md), because no single setting of this build reproduces the whole file: most of it with GCC
// 2.8.1 -O2 -G0 and gas; Credits_Update_80136730, Credits_UpdateParticles_80136E7C,
// Credits_UpdateMeshColours_8013748C: GCC 2.8.1 -O2 -G0 -mhard-float with gas; Credits_Main_80136000: GCC 2.8.1 -O2
// -G0 -mhard-float with maspsx.
#include "ctx.h"
#include "game.h"

#define RAND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

#define mesh_setaddr(p, a) (((P_TAG_DRAWMESH *)(p))->addr = (u32)(a))

#define mesh_getaddr(p) ((u32)((P_TAG_DRAWMESH *)(p))->addr)

#define mesh_addPrim(ot, p) (mesh_setaddr(p, mesh_getaddr(ot)), mesh_setaddr(ot, p))

typedef struct Unk8 {
    u8 b[8];
} Unk8;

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
} TextPrim;

typedef struct {
    P_TAG ot[4126];
} GfxBuf;

typedef struct ImgRect {
    s16 x;                              // RECT.x (LoadImage)
    s16 y;                              // RECT.y (LoadImage)
    s16 w;                              // RECT.w (LoadImage)
    s16 h;                              // RECT.h (LoadImage)
} ImgRect;

typedef struct {
    u8 phase;                           // 2 at Credits_Init; 1 once the end of the staff text is above y 0x99: the scroll stops and the ending runs (endTimer, fadeOut)
    s16 scroll;                         // text scroll: the first line is drawn at y 0xF0 - scroll; +1 per frame until phase 1
    s32 unk4;
    s32 pictureTimer;                   // frames until the next picture: reloaded 0x26C (docs/credits.md "cross-faded every 0x26C frames"), 0x3C at init, 0x249F00 after the last
    s32 unkC;
    s32 pictureFade;                    // cross-fade counter: 0x10 when a picture changes, counted down to 0; sets the sprite brightness
    s32 nextPicture;                    // index of the next picture for Credits_LoadPicture_80136494 (0-5), +1 after each; 6 starts the last fade, 7 = done
    s32 pictureSlot;                    // VRAM slot 0/1 of the picture shown: toggled before each load, passed as LoadPicture slot, indexes D_80137988_pictureTpages / D_8013798C_pictureCluts
    s32 endTimer;                       // frames since phase 1: 0x21C starts fadeOut, 0x258 fades the BGM, 0x30D ends the module
    s32 fadeOut;                        // screen fade to black: 0x3C at endTimer 0x21C, counted down to 1; a subtractive full-screen tile of 0xFF - fadeOut*4
} Struct801380C0;

typedef struct {
    s8 data[8];
} Struct8;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u32 mode;
    u32 code;
    u32 xy;
    u32 uv;
    u32 wh;
} CaptionPrim;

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

typedef struct Unk801380E8 {
    u8 unk0[4];
    u8 active;                          // 0 = free particle slot
    u8 unk5[7];
} Unk801380E8;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u32 rgbc;
    u32 xy0;
    u32 uvc0;
    u32 xy1;
    u32 uvt1;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} FT4;

typedef struct {
    s16 x;
    s16 y;
    u8 active;
    u8 size;
    s8 dx;
    s8 dy;
    u8 bright;
    u8 pad[3];
} Particle;

typedef struct {
    s16 x;
    s16 y;
    s32 rgb;                            // vertex colour word (Credits_UpdateMeshColours_8013748C)
} Foo;

typedef struct Cell {
    s32 xy;                             // packed screen x/y (Credits_InitMesh_80137374)
    union {
        u32 w;
        u8 b[4];
    } col;
} Cell;

typedef struct {
    unsigned int addr : 24;
    unsigned char len;
} P_TAG_DRAWMESH;

typedef struct {
    unsigned int addr : 24;
    unsigned char len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
} MESH_POLY_G4;

typedef struct {
    u32 xy;
    u32 rgb;
} MESH_POINT;

extern Game D_800EC410_game;
extern Unk8 D_80137830_clearRect;
extern u8 D_80137840_loadListEnd1[];
extern u8 D_80137860_loadListEnd2[];
extern u16 D_80137980_lineCluts[];
extern u8 D_80137880_glyphWidths[];
extern Credits D_801380C0_creditsState;
extern Struct8 D_80137838_vramClearRect;
extern u8 D_80137990_staffText[];
extern u16 D_800AE9D0_rand1;
extern u16 D_80137988_pictureTpages[];
extern u16 D_8013798C_pictureCluts[];
extern Particle D_801380E8_particles[];
extern u16 D_801380B0_particleCluts[];
extern Cell *D_80138568_mesh;
extern MESH_POLY_G4 *D_800EC414_gamePrim;

extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(s32);
extern void ClearImage(void *, s32, s32, s32);
extern void DrawSync(s32);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void VSync(s32);
extern void Sound_StopSEResetVolume_80086248(void);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void Sound_StopAndUnload_800870A8(s32);
extern void LoadImage(ImgRect *arg0, void *arg1);
extern void Sound_FadeOutBGM_800876E4(void);
extern void *Mem_Smalloc_8008C17C(s32);
extern s32 rcos(s32);
extern s32 rsin(s32);

void Credits_Init_80136590(void);
s32 Credits_Update_80136730(void);
void Credits_ClearParticles_80136E58(void);
void Credits_UpdateParticles_80136E7C(void);
void Credits_InitMesh_80137374(void);
void Credits_DrawMesh_801376EC(void);

s32 Credits_Main_80136000(void) {
    Unk8 rect;
    s32 idx;
    s32 i;
    DrawBuffer *p;

    rect = D_80137830_clearRect;
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);

    if (D_800EC410_game.gameMode == 0x1D) {
        Load_StartList_80011194(D_80137840_loadListEnd1);
    } else {
        Load_StartList_80011194(D_80137860_loadListEnd2);
    }
    while (Load_Poll_800116C0() == 0) {
        Cd_Manage_800125B8();
        VSync(2);
    }

    Sound_StopSEResetVolume_80086248();

    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    i = 0;
    p = &D_800EC410_game.db[i];
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0;
    i = 1;
    p = &D_800EC410_game.db[i];
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0;
    D_800EC410_game.bufIdx = 0;
    D_800EC410_game.debugText |= 2;
    Credits_Init_80136590();
    Credits_ClearParticles_80136E58();
    Credits_InitMesh_80137374();

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();

        if (Credits_Update_80136730() != 0) {
            break;
        }

        DrawSync(0);
        VSync(2);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        PutDispEnv(&D_800EC410_game.db[idx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx]);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }

    Sound_StopAndUnload_800870A8(1);

    if (D_800EC410_game.gameMode == 0x1D) {
        D_800EC410_game.gameMode = 0x1A;
        D_800EC410_game.cutscene = 5;
    } else {
        D_800EC410_game.gameMode = 0x1A;
        D_800EC410_game.cutscene = 6;
    }

    return 0;
}

u8 *Credits_DrawLine_8013626C(u8 *str, s32 x, s16 ypos, s32 flags) {
    s32 y;
    TextPrim *p;
    P_TAG *ot;
    u32 semi;
    s32 fade;
    s32 v;
    u32 c;
    u32 c2;
    s32 vis, top, bot;
    s32 cr, len, inv;

    semi = 0;
    fade = 1;

    if (flags & 8) {
        semi = 0x2000000;
        fade = 0;
    }

    flags &= 3;
    cr = 0xD;
    vis = (u16)(ypos + 0x20) <= 0x140;
    y = ypos;
    top = y < 0x10;
    bot = y < 0xE0;
    inv = 0x100 - y;
    len = 5;
    {
        GfxBuf *b = (GfxBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        ot = (P_TAG *)((fade << 2) + (u32)b->ot);
    }

    p = D_800EC410_game.prim;
    // the exits are gotos: break (or a while condition) lets the loop's invariant setup move
    // above the first test; needed for the byte match
    for (;;) {
        c = *str;
        if (c == 0) {
            goto done;
        }

        if (c == cr) {
            str++;
            goto done;
        }

        if (vis) {
            v = 0x80;

            if (top) {
                v = y * 4;
                semi = 0x2000000;
            }

            if (!bot) {
                v = inv * 4;
            }

            if (fade == 0) {
                v = 0x10;
            }

            v = v < 0 ? 0 : (v > 0xFF ? 0xFF : v);
            p->mode = 0xE1000226;
            c2 = (v << 16) | (v << 8) | v | 0x64000000;
            p->code = semi | c2;
            p->xy = (y << 16) | (x & 0xFFFF);
            p->len = len;
            p->wh = 0x100010;
            p->uv = ((c >> 4) << 12) | ((c & 0xF) << 4) | (D_80137980_lineCluts[flags] << 16);
            p->addr = ot->addr;
            ot->addr = (u32)p;
            p++;
            x += D_80137880_glyphWidths[c];
        }

        str++;
    }
done:
    D_800EC410_game.prim = p;
    return str;
}

void Credits_LoadPicture_80136494(s32 index, s32 slot) {
    ImgRect rect;
    u32 *p;

    p = (u32 *)0x80155000;

    if (index != 0) {
        do {
            p += 2;
            p += p[0] >> 2;
            index--;
            p += p[0] >> 2;
        } while (index != 0);
    }

    p += 2;
    rect = *(ImgRect *)((u8 *)p + 4);
    rect.x = 0x1C0;
    rect.y = slot + 0xFE;
    LoadImage(&rect, (u8 *)p + 0xC);
    p += p[0] >> 2;
    rect = *(ImgRect *)((u8 *)p + 4);
    rect.x = (slot << 7) + 0x1C0;
    rect.y = 0;
    LoadImage(&rect, (u8 *)p + 0xC);
}

void Credits_Init_80136590(void) {
    Struct8 rect;

    ((Struct801380C0 *)&D_801380C0_creditsState)->phase = 2;
    ((Struct801380C0 *)&D_801380C0_creditsState)->unk4 = 0;
    ((Struct801380C0 *)&D_801380C0_creditsState)->pictureTimer = 0x3C;
    ((Struct801380C0 *)&D_801380C0_creditsState)->unkC = 0;
    ((Struct801380C0 *)&D_801380C0_creditsState)->scroll = 0;
    ((Struct801380C0 *)&D_801380C0_creditsState)->pictureFade = 0;
    ((Struct801380C0 *)&D_801380C0_creditsState)->nextPicture = 0;
    ((Struct801380C0 *)&D_801380C0_creditsState)->pictureSlot = 0;
    ((Struct801380C0 *)&D_801380C0_creditsState)->endTimer = 0;
    ((Struct801380C0 *)&D_801380C0_creditsState)->fadeOut = 0;
    rect = D_80137838_vramClearRect;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
}

void Credits_DrawSonyCaption_80136624(s32 y) {
    CaptionPrim *p;
    P_TAG *ot;

    p = D_800EC410_game.prim;
    ot = (P_TAG *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    p->len = 5;
    p->mode = 0xE1000207;
    p->code = 0x65000000;
    p->xy = (y << 16) | 0x20;
    p->wh = 0x180100;
    p->uv = 0x3E9CC800;
    p->addr = ot[2].addr;
    ot[2].addr = (u32)p;
    p++;

    p->len = 5;
    p->mode = 0xE1000208;
    p->code = 0x65000000;
    p->xy = (y << 16) | 0x120;
    p->wh = 0x180040;
    p->uv = 0x3E9CC800;
    p->addr = ot[2].addr;
    ot[2].addr = (u32)p;
    p++;

    D_800EC410_game.prim = p;
}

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

void Credits_ClearParticles_80136E58(void) {
    s32 i;
    Unk801380E8 *p;

    i = 0x5F;
    p = ((Unk801380E8 *)&D_801380E8_particles);
    do {
        p->active = 0;
        i--;
        p++;
    } while (i >= 0);
}

void Credits_UpdateParticles_80136E7C(void) {
    s32 i;
    s32 j;
    s32 cy;
    s16 cx;
    GfxBuf *b2;
    Particle *p;
    FT4 *prim;
    GfxBuf *b;
    s16 w;
    s16 h;
    s32 t;

    for (i = 0x5F, p = D_801380E8_particles; i >= 0; i--, p++) {
        if (p->active == 0) {
            if ((RND() >> 8) & 3) {
                continue;
            }

            p->active = (RND() >> 8) & 7;
            p->x = ((RND() >> 7) & 0x1FE) + 0x40;
            p->y = -0x40;
            p->dx = 0xFF - ((RND() >> 8) & 7);
            p->dy = ((RND() >> 8) & 0xF) + 2;
            p->size = ((RND() >> 8) & 0x3F) + 4;
            p->bright = ((RND() >> 8) & 0x1F) + 8;
        }

        p->x += p->dx;
        p->y += p->dy;
        if (p->x < -0x20 - p->size || p->y >= 0x121) {
            p->active = 0;
        }
    }

    i = 0x5F;
    p = D_801380E8_particles;
    prim = D_800EC410_game.prim;
    b = (GfxBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    do {
        if (p->active != 0) {
            w = p->size;
            h = (u32)((p->size * 285) << 8) / 92160;
            prim->len = 9;
            prim->rgbc = (p->bright << 16) | (p->bright << 8) | p->bright | 0x2E000000;
            prim->xy0 = (p->y << 16) | (p->x & 0xFFFF);
            prim->xy1 = (p->y << 16) | ((p->x + w) & 0xFFFF);
            prim->xy2 = ((p->y + h) << 16) | (p->x & 0xFFFF);
            prim->xy3 = ((p->y + h) << 16) | ((p->x + w) & 0xFFFF);
            prim->uvc0 = D_801380B0_particleCluts[p->active] << 16;
            prim->uvt1 = 0x3B003F;
            prim->uv2 = 0x3F00;
            prim->uv3 = 0x3F3F;
            prim->addr = b->ot[0xFF0].addr;
            b->ot[0xFF0].addr = (u32)prim;
            prim++;
        }

        i--;
        p++;
    } while (i >= 0);

    D_800EC410_game.prim = prim;

    if (D_800EC410_game.gameMode == 0x1E) {
        t = D_800EC410_game.frame & 0x1F;
        if (t >= 0x10) {
            t = 0x1F - t;
        }

        t = t / 2 + 0x40;
        cy = 0x80;
        h = (u32)((t * 285) << 8) / 92160;
        j = D_800EC410_game.bufIdx;
        prim->len = 9;
        prim->rgbc = 0x2F000000;
        prim->uvc0 = 0x7E2D80C0;
        prim->uvt1 = 0x7B80FF;
        prim->uv2 = 0xBFC0;
        prim->uv3 = 0xBFFF;
        cx = 0x60;
        prim->xy0 = ((cy - h) << 16) | ((cx - (s16)t) & 0xFFFF);
        prim->xy1 = ((cy - h) << 16) | (((s16)t + cx) & 0xFFFF);
        prim->xy2 = ((h + cy) << 16) | ((cx - (s16)t) & 0xFFFF);
        prim->xy3 = ((h + cy) << 16) | (((s16)t + cx) & 0xFFFF);
        b2 = (GfxBuf *)D_800EC410_game.db[j].ot;
        prim->addr = b2->ot[0xFF0].addr;
        b2->ot[0xFF0].addr = (u32)prim;
        D_800EC410_game.prim = prim + 1;
    }
}

void Credits_InitMesh_80137374(void) {
    Foo *p;
    s32 i;
    s32 j;
    s32 base;
    s32 ang;
    s32 r;

    (*(Foo **)&D_80138568_mesh) = (Foo *)Mem_Smalloc_8008C17C(0x600);
    p = (*(Foo **)&D_80138568_mesh);
    base = 0;
    i = 0;
    do {
        j = 0;
        ang = base;
        do {
            r = (i * i * 300) / 144;
            p->x = ((rcos(ang) * r) >> 12) + 0xC0;
            p->y = ((rsin(ang) * r) >> 12) + 0x78;
            p->rgb = 0;
            ang += 0x100;
            j++;
            p++;
        } while (j < 16);

        i++;
        base += 0x80;
    } while (i < 12);
}

void Credits_UpdateMeshColours_8013748C(void) {
    Cell *p;
    Cell *c;
    Cell *l;
    Cell *r;
    s32 i;
    s32 x;
    s32 v;
    s32 f;

    i = 12;
    p = D_80138568_mesh + 0xB0;
    f = D_800EC410_game.gameMode == 0x1E;
    do {
        x = 0;
        do {
            r = (x == 15) ? p - 15 : p + 1;
            l = (x == 0) ? p + 15 : p - 1;

            if (!f) {
                p->col.b[0] = ((r - 16)->col.b[0] + (l - 16)->col.b[0] + ((p - 16)->col.b[0] * 2)) >> 2;
                p->col.b[1] = ((r - 16)->col.b[1] + (l - 16)->col.b[1] + ((p - 16)->col.b[1] * 2)) >> 2;
                p->col.b[2] = ((r - 16)->col.b[2] + (l - 16)->col.b[2] + ((p - 16)->col.b[2] * 2)) >> 2;
            } else {
                p->col.b[0] = ((r - 16)->col.b[0] + (l - 16)->col.b[0] + ((p - 16)->col.b[0] * 2)) >> 4;
                p->col.b[1] = ((r - 16)->col.b[1] + (l - 16)->col.b[1] + ((p - 16)->col.b[1] * 2)) >> 3;
                p->col.b[2] = ((r - 16)->col.b[2] + (l - 16)->col.b[2] + ((p - 16)->col.b[2] * 2)) >> 2;
            }

            p++;
            x++;
        } while (x < 16);

        i--;
        p -= 32;
    } while (i >= 2);

    p = D_80138568_mesh;
    c = p + 15;
    i = 15;
    do {
        c->col.w = 0;
        i--;
        c--;
    } while (i >= 0);

    if (D_800EC410_game.frame & 0xFF) {
        v = D_800EC410_game.frame << 5;

        for (i = 0; i < 16; i++) {
            p[i].col.w += (((rsin(v + (i << 8)) + 0x1000) >> 6) & 0xFF) << 8;
        }

        v = (D_800EC410_game.frame << 5) + 0x555;

        for (i = 0; i < 16; i++) {
            p[i].col.w += ((rsin(v + (i << 8)) + 0x1000) >> 6) & 0xFF;
        }

        v = (D_800EC410_game.frame << 5) + 0xAAA;

        for (i = 0; i < 16; i++) {
            p[i].col.w += ((((rsin(v + (i << 8)) + 0x1000) >> 6) & 0xFF) << 16);
        }
    }
}

void Credits_DrawMesh_801376EC(void) {
    MESH_POLY_G4 *poly;
    MESH_POINT *src;
    MESH_POINT *next;
    u32 *ot;
    s32 i;
    s32 j;

    poly = D_800EC410_game.prim;
    src = (*(MESH_POINT **)&D_80138568_mesh);
    ot = D_800EC410_game.ot + 0xFFF;
    Credits_UpdateMeshColours_8013748C();

    i = 0;

    do {
        j = 0;
        do {
            next = (j == 15) ? src - 15 : src + 1;

            *(u32 *)&poly->r0 = src->rgb;
            *(u32 *)&poly->r1 = next->rgb;
            *(u32 *)&poly->r2 = src[16].rgb;
            *(u32 *)&poly->r3 = next[16].rgb;
            poly->len = 8;
            poly->code = 0x38;
            *(u32 *)&poly->x0 = src->xy;
            *(u32 *)&poly->x1 = next->xy;
            *(u32 *)&poly->x2 = src[16].xy;
            *(u32 *)&poly->x3 = next[16].xy;

            mesh_addPrim(ot, poly);
            poly++;
            src++;
            j++;
        } while (j < 16);

        i++;
    } while (i < 11);

    D_800EC414_gamePrim = poly;
}
