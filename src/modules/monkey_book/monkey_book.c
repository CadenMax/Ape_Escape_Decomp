// monkey_book.c: the Monkey Book (mode 0x1C), 0x80136000-0x80138E80, MonkeyBook_DrawText_80136000 ..
// MonkeyBook_UploadPortrait_80138D7C in address order (25 functions). One of the developers' original files,
// recovered from the link layout: it opens the module, at its load address; it runs to the end of the module's
// code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 6 of its
// function starts could begin an object unseen (16-aligned, no padding before them); the rodata order ties 4 of
// them to the functions before it and the other 2 show nothing either way, so it is one file as far as the layout
// shows. The file name is ours: no string in the module names a source file. One setting builds the whole file: GCC
// 2.8.1 -O2 -G0 -mhard-float with gas, pinned for each of its functions (tools/compiler_assignments.json).
#include "ctx.h"
#include "game.h"
#include "tag24.h"
#include "libgpu.h"
#include "roomgrid.h"
#include "pad.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 tpage;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
    s16 w;
    s16 h;
} SprtT;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} PolyGT4;

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct SourceEntry {
    u16 offset;
    u8 type, pad;
} SourceEntry;

typedef struct Archive {
    u8 count;
    char pad[3];
    SourceEntry entries[1];
} Archive;

typedef struct Model {
    char data[32];
} Model;

typedef struct {
    u8 pad[0x2D4];
    s8 selEra;                          // Game.selEra (level-select cursor)
    s8 selStage;                        // Game.selStage
} Save;

typedef struct {
    u16 variant;                        // MonParams.variant; 0x7B ends a room's list
    u8 pad[0x86];
} Obj;

typedef struct {
    s16 active;
    u16 id;
    void *ptr;
} Slot;

typedef struct {
    u8 count;
    u8 pad[15];
} Stage;

typedef struct {
    u8 roomCount;                       // rooms in the level (level info table at 0x80102400)
    u8 pad[15];
} UnkA;

typedef struct {
    u16 variant;                        // MonParams.variant; 0x7B ends a room's list
    u8 pad[134];
} UnkB;

typedef struct {
    s16 x;
    s16 y;
    u8 text[0x20];
} Label;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r;
    u8 g;
    u8 b;
    u8 code;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Tile;

typedef struct {
    u8 tag[3], len;
    u32 code;
} Mode;

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    u32 tag;
    u32 code;
} DrMode;

typedef struct {
    s16 active;
    s16 id;
    void *ptr;
} DrawMonkeyGridSlot;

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
} DrawMonkeyStatsObj;

typedef struct {
    s16 active;
    u16 id;
    DrawMonkeyStatsObj *ptr;
} DrawMonkeyStatsSlot;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    s16 m[3][3];
    s32 t[3];
} Mat;

typedef struct {
    unsigned char field0;
    unsigned char count;
    unsigned char pad2[14];
} Entry;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 code;
} Tpage;

extern Game D_800EC410_game;
extern u8 D_80139230_glyphWidths[];
extern u8 *D_800EC414_gamePrim;
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180_aspectMatrix;
extern u8 D_801391C8_loadList[];
extern s16 D_801391BA_stageIdx;
extern Unk8 D_80138EBC_clearRect;
extern s16 D_8013AF7E;
extern s16 D_801391B6_fadeState;
extern s16 D_8013AF90;
extern s16 D_801391AA_showTotal;
extern s16 D_801391AC_totalMonkeys;
extern s16 D_801391AE_caughtMonkeys;
extern s16 D_801391B0_cursor;
extern s16 D_801391B2_nextMonkey;
extern s16 D_801391B8_fadeLevel;
extern s16 D_801391BC_furthestStage;
extern s16 D_801391BE_stageSlide;
extern s32 D_801391C0_spinAngle;
extern s32 D_801391C4_spinSpeed;
extern u8 D_80139200_stageOrder[];
extern u8 D_80139214_selToStage[];
extern u8 D_80139340_stageAllCaught[]; // [level] = 1 when Save_StageStatus >= 2 (levels 1-24; see Stage_UpdateClearStatus_80097CDC for when 2 is set)
extern u8 D_80139468_caughtDigits[];
extern u8 D_80139470_totalDigits[];
extern u8 *D_80139478_monkeyData;
extern Model *D_8013947C_models;
extern Save D_800F4410_gameHi;
extern s16 D_801391B4_monkeyCount;
extern Slot D_80139368_monkeyList[];
extern u8 D_801391E0_digitGlyphs[];
extern short D_801391A8_page;
extern u8 D_801391EC_stageEra[];
extern s8 D_80139180_stageNameIndex[];
extern u8 D_80139108_eraNames[];
extern u8 D_80138FC8_stageNames[];
extern Label D_80138F80_listLabels[];
extern Pad D_800E53E0_pad;
extern s32 D_800E5548_padRepeat;
extern Label D_80138EF0_statLabels[];
extern s32 D_80139330_statGlow;
extern s32 D_80139334_statGlowDir;
extern u8 D_800E7DC0_projVerts[];
extern char D_80138EDC_strTimPmode[];

extern void VectorNormal(VECTOR *, VECTOR *);
extern int SquareRoot0(int);
extern void ApplyMatrixLV(MATRIX *, VECTOR *, VECTOR *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void func_8014019C(void);
extern s32 func_80139F20(void);
extern void func_80139A54(s32);
extern void func_80139A80(void);
extern void DrawSync(s32 arg);
extern void VSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void ClearImage(void *, s32, s32, s32);
extern s32 Save_StageStatus_80096660(s32);
extern s32 Save_TotalMonkeysCaught_80096390(s32);
extern void Mem_Init_8008C0FC(void);
extern u8 *Mem_Smalloc_8008C17C(s32);
extern void RoomModel_Bind_80015C54(Model *, void *);
extern void SetGeomScreen(s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Room_ApplyFog_80032418(void);
extern void Matrix_Identity_8004639C(void *);
extern s32 Stage_FirstRoom_8009772C(s32);
extern u8 *Save_GetRoomMonkeyStates_80096384(void);
extern void Cd_ReadSectors_800113CC(s32, s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void RotMatrixZ(s32, Mat *);
extern void RotMatrixY(s32, Mat *);
extern void RotMatrixX(s32, Mat *);
extern void RoomModel_Project_8001610C(s32, Mat *, u8 *);
extern void Model_DrawFlags7_8001A434(Tag *, u8 *, s32);
extern s32 Math_StepToward_800463C4(s32, s32, s32);
extern void Cd_Sync_8001256C(s32);
extern void LoadImage2(RECT *rect, u32 *data);
extern void printf(char *fmt, u32 arg);

static inline void addpDrawText(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

static inline void addpDrawButtonIcons(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }

s32 MonkeyBook_TextWidth_80136120(u8 *str);
s32 MonkeyBook_Init_80136CC4(void);
s32 MonkeyBook_BuildMonkeyList_80136FF0(void);
s32 MonkeyBook_FormatNumber3_8013734C(s16 num, u8 *buf);
int MonkeyBook_Update_80137470(void);
s32 MonkeyBook_ListPage_801374DC(void);
s32 MonkeyBook_DetailPage_801378C4(void);
s32 MonkeyBook_DrawButtonIcons_80137C04(void);
s32 MonkeyBook_DrawClearMarks_80137D40(void);
s32 MonkeyBook_DrawMonkeyGrid_80137EF8(void);
s32 MonkeyBook_DrawMonkeyStats_80138428(void);
s32 MonkeyBook_DrawPortrait_801388A4(void);
s32 MonkeyBook_DrawSpinningModel_80138978(void);
int MonkeyBook_TotalMonkeys_80138ABC(void);
s32 MonkeyBook_UpdateFade_80138AEC(void);
s32 MonkeyBook_DrawFade_80138C44(void);
s32 MonkeyBook_UploadPortrait_80138D7C(void);

// ---- Text, panels and the camera ------------------------------------------

void MonkeyBook_DrawText_80136000(u8 *str, s32 x, s32 y, s32 clutY) {
    u8 *prim = D_800EC410_game.prim;
    Tag *ot = (Tag *)D_800EC410_game.ot;
    SprtT *sprt;
    u8 c;

    if (x < 0) {
        x = 0xC0 - MonkeyBook_TextWidth_80136120(str) / 2;
    }

    for (c = *str; c != 0; c = *str) {
        sprt = (SprtT *)prim;
        sprt->len = 5;
        sprt->tpage = 0xE1000226;
        sprt->code = 0x67;
        sprt->x0 = x;
        sprt->y0 = y;
        sprt->u0 = (c & 0xF) << 4;
        sprt->v0 = c & 0xF0;
        sprt->clut = ((clutY + 0xF8) << 6) | 0x1C;
        sprt->w = 0x10;
        sprt->h = 0x10;
        addpDrawText(ot, prim);
        prim += 0x18;
        str++;
        x += D_80139230_glyphWidths[c];
    }

    D_800EC410_game.prim = prim;
}

s32 MonkeyBook_TextWidth_80136120(u8 *str) {
    s32 sum;

    sum = 0;

    if (*str != 0) {
        do {
            sum += D_80139230_glyphWidths[*str];
            str++;
        } while (*str != 0);
    }

    return sum;
}

// Six Gouraud pieces: the top row and the middle row (y + 8 .. y + h - 8); no bottom edge is drawn.
s32 MonkeyBook_DrawBluePanel_80136160(s32 x, s32 y, s32 w, s32 h) {
    PolyGT4 *p;
    u32 *ot;
    s32 i;
    s32 c;
    s32 d;
    s32 wm, hm;

    p = D_800EC410_game.prim;
    ot = D_800EC410_game.ot;
    wm = w - 8;
    hm = h - 8;

    for (i = 0; i < 6; i++) {
        *((u8 *)p + 3) = 0xC;
        p->code = 0x3E;

        if (i < 3) {
            p->r0 = 0; p->g0 = 0; p->b0 = 0xC8;
            p->r1 = 0; p->g1 = 0; p->b1 = 0xC8;
            p->r2 = 0; p->g2 = 0; p->b2 = 0xC8 - 0x640 / (h + 8);
            p->r3 = 0; p->g3 = 0; p->b3 = 0xC8 - 0x640 / (h + 8);
        } else {
            p->r0 = 0; p->g0 = 0; p->b0 = 0xC8 - 0xC8 / (h + 8);
            p->r1 = 0; p->g1 = 0; p->b1 = 0xC8 - 0xC8 / (h + 8);
            p->r2 = 0; p->g2 = 0; p->b2 = 0xC8 - (h - 16) * 0xC8 / (h + 8);
            p->r3 = 0; p->g3 = 0; p->b3 = 0xC8 - (h - 16) * 0xC8 / (h + 8);
        }

        switch (i) {
        case 0:
            p->x0 = x; p->y0 = y; p->x1 = x + 8; p->y1 = y;
            p->x2 = x; p->y2 = y + 8; p->x3 = x + 8; p->y3 = y + 8;
            p->u0 = 0x80; p->v0 = 0xA0; p->u1 = 0x88; p->v1 = 0xA0;
            p->u2 = 0x80; p->v2 = 0xA8; p->u3 = 0x88; p->v3 = 0xA8;
            break;
        case 1:
            p->x0 = x + w - 8; p->y0 = y; p->x1 = x + w; p->y1 = y;
            p->x2 = x + w - 8; p->y2 = y + 8; p->x3 = x + w; p->y3 = y + 8;
            p->u0 = 0x90; p->v0 = 0xA0; p->u1 = 0x98; p->v1 = 0xA0;
            p->u2 = 0x90; p->v2 = 0xA8; p->u3 = 0x98; p->v3 = 0xA8;
            break;
        case 2:
            p->x0 = x + 8; p->y0 = y; p->x1 = x + wm; p->y1 = y;
            p->x2 = x + 8; p->y2 = y + 8; p->x3 = x + wm; p->y3 = y + 8;
            p->u0 = 0x88; p->v0 = 0xA0; p->u1 = 0x90; p->v1 = 0xA0;
            p->u2 = 0x88; p->v2 = 0xA8; p->u3 = 0x90; p->v3 = 0xA8;
            break;
        case 3:
            p->x0 = x; p->y0 = y + 8; p->x1 = x + 8; p->y1 = y + 8;
            p->x2 = x; p->y2 = y + hm; p->x3 = x + 8; p->y3 = y + hm;
            p->u0 = 0x80; p->v0 = 0xA8; p->u1 = 0x88; p->v1 = 0xA8;
            p->u2 = 0x80; p->v2 = 0xB0; p->u3 = 0x88; p->v3 = 0xB0;
            break;
        case 4:
            p->x0 = x + w - 8; p->y0 = y + 8; p->x1 = x + w; p->y1 = y + 8;
            p->x2 = x + w - 8; p->y2 = y + hm; p->x3 = x + w; p->y3 = y + hm;
            p->u0 = 0x90; p->v0 = 0xA8; p->u1 = 0x98; p->v1 = 0xA8;
            p->u2 = 0x90; p->v2 = 0xB0; p->u3 = 0x98; p->v3 = 0xB0;
            break;
        case 5:
            p->x0 = x + 8; p->y0 = y + 8; p->x1 = x + wm; p->y1 = y + 8;
            p->x2 = x + 8; p->y2 = y + hm; p->x3 = x + wm; p->y3 = y + hm;
            p->u0 = 0x88; p->v0 = 0xA8; p->u1 = 0x90; p->v1 = 0xA8;
            p->u2 = 0x88; p->v2 = 0xB0; p->u3 = 0x90; p->v3 = 0xB0;
            break;
        }

        p->clut = 0x77AB;
        p->tpage = 0x3A;
        addp(ot, p);
        p++;
    }

    (*(PolyGT4 **)&D_800EC414_gamePrim) = p;
    return 0;
}

// Not called anywhere in the module: a nine-piece variant of MonkeyBook_DrawBluePanel.
s32 MonkeyBook_DrawPanel_80136554(s32 x, s32 y, s32 w, s32 h) {
    POLY_FT4 *p;
    u32 *ot;
    s32 i;
    s32 wm = w - 8;
    s32 hm = h - 8;

    p = D_800EC410_game.prim;
    ot = D_800EC410_game.ot;

    for (i = 0; i < 9; i++) {
        *((u8 *)p + 3) = 9;
        p->code = 0x2E;
        p->r0 = 0x40;
        p->g0 = 0x40;
        p->b0 = 0x40;

        switch (i) {
        case 0:
            p->x0 = x; p->y0 = y; p->x1 = x + 8; p->y1 = y;
            p->x2 = x; p->y2 = y + 8; p->x3 = x + 8; p->y3 = y + 8;
            p->u0 = 0x80; p->v0 = 0xA0; p->u1 = 0x88; p->v1 = 0xA0;
            p->u2 = 0x80; p->v2 = 0xA8; p->u3 = 0x88; p->v3 = 0xA8;
            break;
        case 1:
            p->x0 = x + 8; p->y0 = y; p->x1 = x + wm; p->y1 = y;
            p->x2 = x + 8; p->y2 = y + 8; p->x3 = x + wm; p->y3 = y + 8;
            p->u0 = 0x88; p->v0 = 0xA0; p->u1 = 0x90; p->v1 = 0xA0;
            p->u2 = 0x88; p->v2 = 0xA8; p->u3 = 0x90; p->v3 = 0xA8;
            break;
        case 2:
            p->x0 = x + w - 8; p->y0 = y; p->x1 = x + w; p->y1 = y;
            p->x2 = x + w - 8; p->y2 = y + 8; p->x3 = x + w; p->y3 = y + 8;
            p->u0 = 0x90; p->v0 = 0xA0; p->u1 = 0x98; p->v1 = 0xA0;
            p->u2 = 0x90; p->v2 = 0xA8; p->u3 = 0x98; p->v3 = 0xA8;
            break;
        case 3:
            p->x0 = x; p->y0 = y + 8; p->x1 = x + 8; p->y1 = y + 8;
            p->x2 = x; p->y2 = y + hm; p->x3 = x + 8; p->y3 = y + hm;
            p->u0 = 0x80; p->v0 = 0xA8; p->u1 = 0x88; p->v1 = 0xA8;
            p->u2 = 0x80; p->v2 = 0xB0; p->u3 = 0x88; p->v3 = 0xB0;
            break;
        case 4:
            p->x0 = x + 8; p->y0 = y + 8; p->x1 = x + wm; p->y1 = y + 8;
            p->x2 = x + 8; p->y2 = y + hm; p->x3 = x + wm; p->y3 = y + hm;
            p->u0 = 0x88; p->v0 = 0xA8; p->u1 = 0x90; p->v1 = 0xA8;
            p->u2 = 0x88; p->v2 = 0xB0; p->u3 = 0x90; p->v3 = 0xB0;
            break;
        case 5:
            p->x0 = x + w - 8; p->y0 = y + 8; p->x1 = x + w; p->y1 = y + 8;
            p->x2 = x + w - 8; p->y2 = y + hm; p->x3 = x + w; p->y3 = y + hm;
            p->u0 = 0x90; p->v0 = 0xA8; p->u1 = 0x98; p->v1 = 0xA8;
            p->u2 = 0x90; p->v2 = 0xB0; p->u3 = 0x98; p->v3 = 0xB0;
            break;
        case 6:
            p->x0 = x; p->y0 = y + h - 8; p->x1 = x + 8; p->y1 = y + h - 8;
            p->x2 = x; p->y2 = y + h; p->x3 = x + 8; p->y3 = y + h;
            p->u0 = 0x80; p->v0 = 0xB0; p->u1 = 0x88; p->v1 = 0xB0;
            p->u2 = 0x80; p->v2 = 0xB8; p->u3 = 0x88; p->v3 = 0xB8;
            break;
        case 7:
            p->x0 = x + 8; p->y0 = y + h - 8; p->x1 = x + wm; p->y1 = y + h - 8;
            p->x2 = x + 8; p->y2 = y + h; p->x3 = x + wm; p->y3 = y + h;
            p->u0 = 0x88; p->v0 = 0xB0; p->u1 = 0x90; p->v1 = 0xB0;
            p->u2 = 0x88; p->v2 = 0xB8; p->u3 = 0x90; p->v3 = 0xB8;
            break;
        case 8:
            p->x0 = x + w - 8; p->y0 = y + h - 8; p->x1 = x + w; p->y1 = y + h - 8;
            p->x2 = x + w - 8; p->y2 = y + h; p->x3 = x + w; p->y3 = y + h;
            p->u0 = 0x90; p->v0 = 0xB0; p->u1 = 0x98; p->v1 = 0xB0;
            p->u2 = 0x90; p->v2 = 0xB8; p->u3 = 0x98; p->v3 = 0xB8;
            break;
        }

        p->clut = 0x77AB;
        p->tpage = 0x5A;
        addp(ot, p);
        p++;
    }

    (*(POLY_FT4 **)&D_800EC414_gamePrim) = p;
    return 0;
}

void MonkeyBook_LookAt_801368E8(SVECTOR *a, SVECTOR *b)
{
    VECTOR d;
    VECTOR n;
    int cy;
    int sy;
    int ny;
    int r;

    D_800E7980_viewMatrix.t[0] = -a->vx;
    D_800E7980_viewMatrix.t[1] = -a->vy;
    D_800E7980_viewMatrix.t[2] = -a->vz;

    d.vx = b->vx - a->vx;
    d.vy = 0;
    d.vz = b->vz - a->vz;
    if (d.vx == 0 && d.vz == 0) {
        d.vz = 0x1000;
    }

    VectorNormal(&d, &n);
    cy = n.vz;
    sy = -n.vx;
    d.vy = b->vy - a->vy;
    VectorNormal(&d, &n);
    ny = n.vy;
    r = SquareRoot0(n.vz * n.vz + n.vx * n.vx);
    D_800E7980_viewMatrix.m[0][0] = cy;
    D_800E7980_viewMatrix.m[0][1] = 0;
    D_800E7980_viewMatrix.m[0][2] = sy;
    D_800E7980_viewMatrix.m[1][0] = (sy * ny) >> 12;
    D_800E7980_viewMatrix.m[1][1] = r;
    D_800E7980_viewMatrix.m[1][2] = (-(ny * cy)) >> 12;
    D_800E7980_viewMatrix.m[2][0] = (-(r * sy)) >> 12;
    D_800E7980_viewMatrix.m[2][1] = ny;
    D_800E7980_viewMatrix.m[2][2] = (r * cy) >> 12;
    ApplyMatrixLV(&D_800E7980_viewMatrix, (VECTOR *)D_800E7980_viewMatrix.t, (VECTOR *)D_800E7980_viewMatrix.t);
    CompMatrix(&D_800AF180_aspectMatrix, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}

u8 *MonkeyBook_NthString_80136A88(u8 *p, s32 n) {
    s32 i;

    i = 0;

    if (n > 0) {
        do {
            if (*p == 0) {
                i++;
            }

            p++;
        } while (i < n);
    }

    return p;
}

// ---- Main loop ------------------------------------------------------------

s32 MonkeyBook_Main_80136AB8(void) {
    Unk8 rect;
    s16 var_s2;
    s32 temp;
    s32 idx;
    s32 i;
    DrawBuffer *buf;

    rect = D_80138EBC_clearRect;
    Load_StartList_80011194(D_801391C8_loadList);

    while (Load_Poll_800116C0() >= 0) {
        Cd_Manage_800125B8();
    }

    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);

    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    i = 0;
    buf = &D_800EC410_game.db[i];
    buf->draw.r0 = 0;
    buf->draw.g0 = 0;
    buf->draw.b0 = 0;
    i = 1;
    buf = &D_800EC410_game.db[i];
    buf->draw.r0 = 0;
    buf->draw.g0 = 0;
    buf->draw.b0 = 0;

    D_800EC410_game.bufIdx = 0;
    MonkeyBook_Init_80136CC4();

    while (1) {
        Pad_Update_80013254(2);
        Gfx_SwapBuffers_8005DF78();

        if (MonkeyBook_UpdateFade_80138AEC() < 0) {
            break;
        }

        if (MonkeyBook_Update_80137470() < 0) {
            // Repeated stores preserve GCC loop-invariant scheduling.
            D_801391B6_fadeState = 2;
            D_801391B6_fadeState = 2;
            D_801391B6_fadeState = 2;
        }

        DrawSync(0);
        VSync(0);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        PutDispEnv(&D_800EC410_game.db[idx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }

    D_800EC410_game.monkeyBookStageIdx = D_801391BA_stageIdx;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    D_800EC410_game.gameMode = 0x15;
    return 0;
}

s32 MonkeyBook_Init_80136CC4(void) {
    Archive *archive = (Archive *)0x80154000;
    s32 i;
    s16 count;
    u8 key;

    D_801391AA_showTotal = 0;

    if (Save_StageStatus_80096660(0x18) > 0) {
        D_801391AA_showTotal = 1;
    }

    D_801391AC_totalMonkeys = MonkeyBook_TotalMonkeys_80138ABC();
    D_801391AE_caughtMonkeys = Save_TotalMonkeysCaught_80096390(0);
    MonkeyBook_FormatNumber3_8013734C(D_801391AE_caughtMonkeys, D_80139468_caughtDigits);

    if (D_801391AA_showTotal != 0) {
        MonkeyBook_FormatNumber3_8013734C(D_801391AC_totalMonkeys, D_80139470_totalDigits);
    } else {
        D_80139470_totalDigits[0] = 0x7F;
        D_80139470_totalDigits[1] = 0x7F;
        D_80139470_totalDigits[2] = 0;
    }

    D_801391BC_furthestStage = 1;

    for (i = 1; i < 25; i++) {
        D_80139340_stageAllCaught[i] = 0;

        if (Save_StageStatus_80096660(i) >= 2) {
            D_80139340_stageAllCaught[i] = 1;
        }

        if (Save_StageStatus_80096660(i) > 0) {
            D_801391BC_furthestStage = i;
        }
    }

    D_801391B0_cursor = 0;
    D_801391B2_nextMonkey = 0;
    D_801391BE_stageSlide = 0;
    D_801391BA_stageIdx = 0;

    for (i = 0; D_80139200_stageOrder[i] < 25; i++) {
        if (D_80139214_selToStage[D_800F4410_gameHi.selStage + D_800F4410_gameHi.selEra * 3] == D_80139200_stageOrder[i]) {
            D_801391BA_stageIdx = i;
            break;
        }
    }
    while (D_80139200_stageOrder[D_801391BA_stageIdx] > D_801391BC_furthestStage) {
        D_801391BA_stageIdx--;
    }

    D_801391B6_fadeState = 0;
    D_801391B8_fadeLevel = 0x1E;
    MonkeyBook_BuildMonkeyList_80136FF0();
    Mem_Init_8008C0FC();
    count = archive->count;
    D_8013947C_models = (Model *)Mem_Smalloc_8008C17C(count * 32);

    for (i = 1; i <= count; i++) {
        if (((SourceEntry *)archive)[i].type == 2) {
            RoomModel_Bind_80015C54(&D_8013947C_models[i - 1],
                         (u32 *)archive + ((SourceEntry *)archive)[i].offset);
        }
    }

    SetGeomScreen(0xA4);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060_roomGrid.fogScale = 0;
    D_800EC060_roomGrid.fogStart = 4096;
    D_800EC060_roomGrid.modelFarZ = 4096;
    *(s32 *)&D_800EC060_roomGrid.fogColour = 0;
    Room_ApplyFog_80032418();
    Matrix_Identity_8004639C(((char *)&D_800E7980_viewMatrix));
    D_801391C0_spinAngle = 0;
    D_801391C4_spinSpeed = 16;
    D_80139478_monkeyData = Mem_Smalloc_8008C17C(0x4800);
    return 0;
}

// ---- Monkey list ----------------------------------------------------------

s32 MonkeyBook_BuildMonkeyList_80136FF0(void) {
    Obj *base;
    Stage *lv;
    u8 *types;
    s32 first;
    s32 n;
    s32 i, j, k;
    s32 id;

    D_801391B0_cursor = 0;
    D_801391B2_nextMonkey = 0;
    D_801391B4_monkeyCount = 0;

    for (i = 0; i < 32; i++) {
        D_80139368_monkeyList[i].ptr = 0;
        D_80139368_monkeyList[i].active = 0;
        D_80139368_monkeyList[i].id = 0;
    }

    lv = (Stage *)0x80102400;
    id = D_80139200_stageOrder[D_801391BA_stageIdx];
    n = lv[id].count;

    if (id == 0x18) {
        for (i = 0x19; i < 0x1E; i++) {
            n += lv[i].count;
        }
    }

    base = (Obj *)0x80158000;
    first = Stage_FirstRoom_8009772C(D_80139200_stageOrder[D_801391BA_stageIdx]);
    types = Save_GetRoomMonkeyStates_80096384();

    for (i = 0; i < n; i++) {
        for (j = 0; j < 8; j++) {
            k = (first + i) * 8 + j;
            if (base[k].variant == 0x7B) {
                break;
            }

            if ((u8)(types[k] - 2) < 2) {
                D_80139368_monkeyList[D_801391B4_monkeyCount].active = 1;
            }

            D_80139368_monkeyList[D_801391B4_monkeyCount].id = base[k].variant;
            D_80139368_monkeyList[D_801391B4_monkeyCount].ptr = &base[k];

            if (++D_801391B4_monkeyCount >= 0x19) {
                D_801391B4_monkeyCount = 0x18;
            }
        }
    }

    return 0;
}

s32 MonkeyBook_MonkeyRecordIndex_801371C0(s32 monkey) {
    UnkA *tblA = (UnkA *)0x80102400;
    UnkB *tblB = (UnkB *)0x80158000;
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    s32 base;
    s32 total;
    u8 idx;

    count = 0;

    for (i = 0; i < D_801391BA_stageIdx; i++) {
        idx = D_80139200_stageOrder[i];
        total = tblA[idx].roomCount;

        if (idx == 0x18) {
            for (j = 0x19; j < 0x1E; j++) {
                total += tblA[j].roomCount;
            }
        }

        base = Stage_FirstRoom_8009772C(D_80139200_stageOrder[i]);

        for (j = 0; j < total; j++) {
            for (k = 0; k < 8; k++) {
                if (tblB[(base + j) * 8 + k].variant == 0x7B) {
                    break;
                }

                count++;
            }
        }
    }

    return count + monkey;
}

s32 MonkeyBook_LoadMonkeyData_80137308(s32 monkey)
{
    s32 record;

    D_801391B6_fadeState = 4;
    record = MonkeyBook_MonkeyRecordIndex_801371C0(monkey);
    Cd_ReadSectors_800113CC(0x54, record * 7, 7, (*(s32 *)&D_80139478_monkeyData));
    return 0;
}

s32 MonkeyBook_FormatNumber3_8013734C(s16 num, u8 *buf) {
    int first;
    u8 second;

    buf[0] = D_801391E0_digitGlyphs[(s16)(num / 100)];
    if (buf[0] == 0x6A) {
        buf[0] = 0xEF;
    }

    first = buf[0];
    second = D_801391E0_digitGlyphs[(s16)((num % 100) / 10)];
    buf[1] = second;

    if (first == 0xEF) {
        if (second == 0x6A) {
            buf[1] = first;
        }
    }

    buf[2] = D_801391E0_digitGlyphs[(s16)(num % 10)];
    buf[3] = 0;
    return 0;
}

// ---- Pages ----------------------------------------------------------------

int MonkeyBook_Update_80137470(void) {
    switch (D_801391A8_page) {
    case 0:
        break;
    case 1:
        if (MonkeyBook_ListPage_801374DC() < 0) {
            return -1;
        }
        break;
    case 2:
        MonkeyBook_DetailPage_801378C4();
        break;
    }

    return 0;
}

s32 MonkeyBook_ListPage_801374DC(void) {
    s32 a;
    s32 b;
    u32 pad;

    a = (s32)MonkeyBook_NthString_80136A88(D_80139108_eraNames, D_801391EC_stageEra[D_801391BA_stageIdx]);
    b = (s32)MonkeyBook_NthString_80136A88(D_80138FC8_stageNames, D_80139180_stageNameIndex[D_80139200_stageOrder[D_801391BA_stageIdx]]);
    MonkeyBook_DrawText_80136000((u8 *)a, 0xC0 - MonkeyBook_TextWidth_80136120((u8 *)a) / 2, 0x18, 1);
    MonkeyBook_DrawText_80136000((u8 *)b, 0xC0 - MonkeyBook_TextWidth_80136120((u8 *)b) / 2, 0x2A, 0);
    MonkeyBook_DrawButtonIcons_80137C04();
    MonkeyBook_DrawText_80136000((u8 *)((s32)D_80138F80_listLabels[0].text), D_80138F80_listLabels[0].x, D_80138F80_listLabels[0].y, 0);
    MonkeyBook_DrawText_80136000((u8 *)((s32)D_80138F80_listLabels[1].text), D_80138F80_listLabels[1].x, D_80138F80_listLabels[1].y, 0);
    MonkeyBook_DrawClearMarks_80137D40();
    MonkeyBook_DrawMonkeyGrid_80137EF8();
    MonkeyBook_DrawBluePanel_80136160(0xC, 0x40, 0x160, 0x90);
    MonkeyBook_DrawSpinningModel_80138978();

    if (D_801391B6_fadeState != 1) {
        return 0;
    }

    if (D_801391BE_stageSlide != 0) {
        if (D_801391BE_stageSlide > 0) {
            D_801391BE_stageSlide--;
        }

        if (D_801391BE_stageSlide < 0) {
            D_801391BE_stageSlide++;
        }

        if (abs(D_801391BE_stageSlide) == 15) {
            MonkeyBook_BuildMonkeyList_80136FF0();
        }

        return 0;
    }

    pad = D_800E53E0_pad.changed & D_800E53E0_pad.held;
    if (pad & 0x800) {
        Sound_PlaySE_800878D0(1);
        return -1;
    }

    if (pad & 0x20) {
        if (D_80139368_monkeyList[D_801391B0_cursor].active == 1) {
            Sound_PlaySE_800878D0(3);
            MonkeyBook_LoadMonkeyData_80137308(D_801391B0_cursor);
            return 0;
        }

        Sound_PlaySE_800878D0(0x30);
        return 0;
    }

    if (D_800E53E0_pad.repeat == 4) {
        if (--D_801391BA_stageIdx < 0) {
            D_801391BA_stageIdx = 0;
        } else {
            Sound_PlaySE_800878D0(0xB);
            D_801391BE_stageSlide = -0x1E;
        }
    }

    if (D_800E5548_padRepeat == 8 && D_801391BE_stageSlide == 0 && D_80139200_stageOrder[D_801391BA_stageIdx + 1] <= D_801391BC_furthestStage) {
        D_801391BA_stageIdx++;
        Sound_PlaySE_800878D0(0xB);
        D_801391BE_stageSlide = 0x1E;
    }

    if (D_800E5548_padRepeat == 0x8000) {
        if (--D_801391B0_cursor < 0) {
            D_801391B0_cursor = 0;
        } else {
            Sound_PlaySE_800878D0(0);
        }
    } else if (D_800E5548_padRepeat == 0x1000) {
        D_801391B0_cursor -= 8;
        if (D_801391B0_cursor < 0) {
            D_801391B0_cursor += 8;
        } else {
            Sound_PlaySE_800878D0(0);
        }
    } else if (D_800E5548_padRepeat == 0x2000) {
        if (++D_801391B0_cursor >= D_801391B4_monkeyCount) {
            D_801391B0_cursor = D_801391B4_monkeyCount - 1;
        } else {
            Sound_PlaySE_800878D0(0);
        }
    } else if (D_800E5548_padRepeat == 0x4000) {
        D_801391B0_cursor += 8;
        if (D_801391B0_cursor >= D_801391B4_monkeyCount) {
            D_801391B0_cursor -= 8;
        } else {
            Sound_PlaySE_800878D0(0);
        }
    }

    return 0;
}

s32 MonkeyBook_DetailPage_801378C4(void) {
    s32 a;
    s32 b;
    s32 i;
    u32 pad;

    a = (s32)MonkeyBook_NthString_80136A88(D_80139108_eraNames, D_801391EC_stageEra[D_801391BA_stageIdx]);
    b = (s32)MonkeyBook_NthString_80136A88(D_80138FC8_stageNames, D_80139180_stageNameIndex[D_80139200_stageOrder[D_801391BA_stageIdx]]);
    MonkeyBook_DrawText_80136000((u8 *)a, 0xC0 - MonkeyBook_TextWidth_80136120((u8 *)a) / 2, 0x18, 1);
    MonkeyBook_DrawText_80136000((u8 *)b, 0xC0 - MonkeyBook_TextWidth_80136120((u8 *)b) / 2, 0x2A, 0);
    MonkeyBook_DrawClearMarks_80137D40();
    MonkeyBook_DrawMonkeyStats_80138428();
    MonkeyBook_DrawPortrait_801388A4();
    MonkeyBook_DrawBluePanel_80136160(0xC, 0x40, 0x160, 0xA0);
    MonkeyBook_DrawSpinningModel_80138978();

    if (D_801391B6_fadeState != 1) {
        return 0;
    }

    pad = D_800E53E0_pad.changed & D_800E53E0_pad.held;
    if (pad & 0x2000) {
        i = D_801391B0_cursor + 1;
        D_801391B2_nextMonkey = D_801391B4_monkeyCount;

        for (; i < D_801391B4_monkeyCount; i++) {
            if (D_80139368_monkeyList[i].active == 1) {
                D_801391B2_nextMonkey = i;
                break;
            }
        }

        if (D_801391B2_nextMonkey >= D_801391B4_monkeyCount) {
            Sound_PlaySE_800878D0(0);

            if (D_80139200_stageOrder[D_801391BA_stageIdx + 1] <= D_801391BC_furthestStage) {
                D_801391BA_stageIdx++;
                MonkeyBook_BuildMonkeyList_80136FF0();
                D_801391B2_nextMonkey = 0;
                D_801391B0_cursor = 0;
            } else {
                D_801391B0_cursor = D_801391B2_nextMonkey = D_801391B4_monkeyCount - 1;
            }

            D_801391A8_page = 1;
            return 0;
        }

        Sound_PlaySE_800878D0(0);
        MonkeyBook_LoadMonkeyData_80137308(D_801391B2_nextMonkey);
    } else if (pad & 0x8000) {
        D_801391B2_nextMonkey = -1;

        for (i = D_801391B0_cursor - 1; i >= 0; i--) {
            if (D_80139368_monkeyList[i].active == 1) {
                D_801391B2_nextMonkey = i;
                break;
            }
        }

        if (D_801391B2_nextMonkey < 0) {
            Sound_PlaySE_800878D0(0);

            if (--D_801391BA_stageIdx >= 0) {
                MonkeyBook_BuildMonkeyList_80136FF0();
                D_801391B0_cursor = D_801391B2_nextMonkey = D_801391B4_monkeyCount - 1;
            } else {
                D_801391BA_stageIdx = 0;
                D_801391B2_nextMonkey = 0;
                D_801391B0_cursor = 0;
            }

            D_801391A8_page = 1;
            return 0;
        }

        Sound_PlaySE_800878D0(0);
        MonkeyBook_LoadMonkeyData_80137308(D_801391B2_nextMonkey);
    } else if (pad & 0xFFFF) {
        Sound_PlaySE_800878D0(1);
        D_801391A8_page = 1;
    }

    return 0;
}

// ---- Drawing --------------------------------------------------------------

s32 MonkeyBook_DrawButtonIcons_80137C04(void) {
    Sprt *t;

    t = (Sprt *)D_800EC410_game.prim;
    t->len = 4;
    t->code = 0x65;
    t->clut = 0x7C5D;
    t->x = 0x64;
    t->y = 0xE0;
    t->w = 0x13;
    t->h = 0x11;
    t->u = 0;
    t->v = 0x98;
    addpDrawButtonIcons(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, t);
    t++;
    t->len = 4;
    t->code = 0x65;
    t->clut = 0x7C1D;
    t->x = 0xDC;
    t->y = 0xE0;
    t->w = 0x13;
    t->h = 0x11;
    t->u = 0;
    t->v = 0x80;
    addpDrawButtonIcons(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, t);
    t++;
    ((Mode *)t)->len = 1;
    ((Mode *)t)->code = 0xE1000217;
    addpDrawButtonIcons(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, t);
    t = (Sprt *)((u8 *)t + 8);
    D_800EC410_game.prim = (u8 *)t;
    return 0;
}

// Two 48x48 marks (x 0x32 and 0x11E, y 0x10) drawn on 21 of every 40 frames, only while the shown level's Save_StageStatus is
// >= 2 (completed: every monkey caught, except levels 0x11, 0x16 and 0x18-0x1D, where the required ones are enough, and 0x1E,
// which is 2 on any clear; Stage_UpdateClearStatus_80097CDC).
s32 MonkeyBook_DrawClearMarks_80137D40(void) {
    Sprt *t;

    t = (Sprt *)D_800EC410_game.prim;

    if (Save_StageStatus_80096660(D_80139200_stageOrder[D_801391BA_stageIdx]) < 2) {
        return 0;
    }

    if (D_800EC410_game.frame % 40 > 20) {
        return 0;
    }

    {
        t->len = 4;
        t->code = 0x65;
        t->clut = 0x3F9C;
        t->x = 0x32;
        t->y = 0x10;
        t->w = 0x30;
        t->h = 0x30;
        t->u = 0;
        t->v = 0;
        addpDrawButtonIcons(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, t);
        t++;
        t->len = 4;
        t->code = 0x65;
        t->clut = 0x3F9C;
        t->x = 0x11E;
        t->y = 0x10;
        t->w = 0x30;
        t->h = 0x30;
        t->u = 0;
        t->v = 0;
        addpDrawButtonIcons(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, t);
        t++;
        ((Mode *)t)->len = 1;
        ((Mode *)t)->code = 0xE1000207;
        addpDrawButtonIcons(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, t);
        t = (Sprt *)((u8 *)t + 8);
        D_800EC410_game.prim = (u8 *)t;
    }

    return 0;
}

s32 MonkeyBook_DrawMonkeyGrid_80137EF8(void) {
    u8 *p;
    SPRT *s;
    s32 off;
    s32 i;
    s32 j;
    DrawMonkeyGridSlot *slot;

    p = D_800EC414_gamePrim;

    if (D_801391BE_stageSlide == 0) {
        off = 0;
    } else if (D_801391BE_stageSlide >= 16) {
        off = (D_801391BE_stageSlide - 30) * 24;
    } else if (D_801391BE_stageSlide < -15) {
        off = (30 - abs(D_801391BE_stageSlide)) * 24;
    } else {
        off = D_801391BE_stageSlide * 24;
    }

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 8; j++) {
            if (i * 8 + j >= D_801391B4_monkeyCount) {
                goto done;
            }

            s = (SPRT *)p;
            *((u8 *)s + 3) = 4;
            s->code = 0x65;
            s->clut = 0x3FDC;
            s->x0 = j * 42 + (s16)(off + 24);
            s->y0 = i * 48 + 0x49;
            s->w = 0x20;
            s->h = 0x1E;
            slot = &((DrawMonkeyGridSlot *)&D_80139368_monkeyList)[i * 8 + j];
            if (slot->active == 0) {
                s->u0 = (D_800EC410_game.frame & 1) * 32 + 0x40;
                s->v0 = 0x3C;
            } else {
                switch (slot->id) {
                case 0:
                    s->u0 = 0x60;
                    s->v0 = 0;
                    break;
                case 0x40:
                    s->u0 = 0x20;
                    s->v0 = 0x1E;
                    break;
                case 0x80:
                    s->u0 = 0x20;
                    s->v0 = 0;
                    break;
                case 0xC0:
                    s->u0 = 0x40;
                    s->v0 = 0;
                    break;
                case 0x100:
                    s->u0 = 0x20;
                    s->v0 = 0x3C;
                    break;
                case 0x140:
                    s->u0 = 0x40;
                    s->v0 = 0x1E;
                    break;
                case 0x180:
                    s->u0 = 0x60;
                    s->v0 = 0x1E;
                    break;
                }
            }

            addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
            p += sizeof(SPRT);
        }
    }
done:
    p[3] = 1;
    ((DrMode *)p)->code = 0xE1000287;
    addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
    p += sizeof(DrMode);

    if (D_801391BE_stageSlide == 0) {
        s = (SPRT *)p;
        *((u8 *)s + 3) = 4;
        s->code = 0x65;
        s->clut = 0x3F9D;
        s->x0 = (s16)(D_801391B0_cursor % 8) * 42 + 15;
        s->y0 = (D_801391B0_cursor / 8) * 48 + 0x3C;
        s->w = 0x30;
        s->h = 0x30;
        s->u0 = 0;
        s->v0 = 0x80;
        addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
        p += sizeof(SPRT);
    }

    if (D_801391BA_stageIdx > 0) {
        s = (SPRT *)p;
        *((u8 *)s + 3) = 4;
        s->code = 0x65;
        s->clut = 0x3F9E;
        s->x0 = 0x12;
        s->y0 = 0xE0;
        s->w = 0x20;
        s->h = 0x10;
        s->u0 = 0;
        s->v0 = 0x40;
        addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
        p += sizeof(SPRT);
    }

    if (D_80139200_stageOrder[D_801391BA_stageIdx] < D_801391BC_furthestStage) {
        s = (SPRT *)p;
        *((u8 *)s + 3) = 4;
        s->code = 0x65;
        s->clut = 0x3F9E;
        s->x0 = 0x146;
        s->y0 = 0xE0;
        s->w = 0x20;
        s->h = 0x10;
        s->u0 = 0;
        s->v0 = 0x30;
        addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
        p += sizeof(SPRT);
    }

    p[3] = 1;
    ((DrMode *)p)->code = 0xE1000207;
    addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
    p += sizeof(DrMode);
    D_800EC410_game.prim = p;
    return 0;
}

s32 MonkeyBook_DrawMonkeyStats_80138428(void) {
    DrawMonkeyStatsObj *obj;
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
    p = (*(PolyG4 **)&D_800EC414_gamePrim);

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

    (*(PolyG4 **)&D_800EC414_gamePrim) = p;
    return 0;
}

s32 MonkeyBook_DrawPortrait_801388A4(void) {
    Sprt *t;

    t = (Sprt *)D_800EC410_game.prim;
    t->len = 4;
    t->code = 0x65;
    t->clut = 0x3F5C;
    t->x = 0x28;
    t->y = 0x58;
    t->w = 0x80;
    t->h = 0x60;
    t->u = 0;
    t->v = 0;
    addpDrawButtonIcons(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, t);
    t = (Sprt *)((u8 *)t + 0x14);
    ((Mode *)t)->len = 1;
    ((Mode *)t)->code = 0xE1000289;
    addpDrawButtonIcons(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, t);
    t = (Sprt *)((u8 *)t + 8);
    D_800EC410_game.prim = (u8 *)t;
    return 0;
}

s32 MonkeyBook_DrawSpinningModel_80138978(void) {
    Mat m;
    SVECTOR a;
    SVECTOR b;
    s32 t;
    DrawBuf *buf;

    b.vy = 0;
    b.vx = 0;
    b.vz = 0xA40;
    a.vy = 0;
    a.vz = 0;
    a.vx = 0;
    MonkeyBook_LookAt_801368E8(&a, &b);
    SetGeomScreen(0xA4);
    Matrix_Identity_8004639C(&m);
    RotMatrixZ(D_801391C0_spinAngle / 8, &m);
    RotMatrixY(D_801391C0_spinAngle / 8, &m);
    RotMatrixX(D_801391C0_spinAngle / 8, &m);
    RoomModel_Project_8001610C((*(s32 *)&D_8013947C_models), &m, D_800E7DC0_projVerts);
    buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    Model_DrawFlags7_8001A434(&buf->ot[0xFFF], D_800E7DC0_projVerts, (*(s32 *)&D_8013947C_models));
    t = Math_StepToward_800463C4(D_801391C4_spinSpeed, 0x10, 0x20);
    D_801391C4_spinSpeed = t;
    D_801391C0_spinAngle += t;
    return 0;
}

// ---- Totals, fades and portraits ------------------------------------------

int MonkeyBook_TotalMonkeys_80138ABC(void)
{
    int total = 0;
    int index = 0;
    Entry *entry = (Entry *)0x80102400;

    for (index = 0; index < 30; index++) {
        total += entry[index].count;
    }

    return total;
}

s32 MonkeyBook_UpdateFade_80138AEC(void) {
    switch (D_801391B6_fadeState) {
    case 0:
    case 3:
        MonkeyBook_DrawFade_80138C44();

        if (--D_801391B8_fadeLevel < 0) {
            D_801391B6_fadeState=1;
            D_801391B8_fadeLevel=0;
        }
        break;
    case 2:
        MonkeyBook_DrawFade_80138C44();

        if (++D_801391B8_fadeLevel > 30) {
            D_801391B6_fadeState=1;
            D_801391B8_fadeLevel=0;
            return -1;
        }
        break;
    case 4:
        Cd_Manage_800125B8();
        MonkeyBook_DrawFade_80138C44();

        if (++D_801391B8_fadeLevel > 15) {
            if (D_801391A8_page == 2) D_801391B0_cursor=D_801391B2_nextMonkey;
            D_801391A8_page=2;
            Cd_Sync_8001256C(0);
            MonkeyBook_UploadPortrait_80138D7C();
            D_801391B6_fadeState=3;
            D_801391B8_fadeLevel=15;
            return 0;
        }
        break;
    case 1: break;
    }

    return 0;
}

s32 MonkeyBook_DrawFade_80138C44(void) {
    u8 *p = D_800EC414_gamePrim;
    s32 c; s32 tp = 0x40;

    if ((u16)(D_801391B6_fadeState - 3) < 2) {
        ((Tile *)p)->r = ((Tile *)p)->g = ((Tile *)p)->b = D_801391B8_fadeLevel * 17;
    } else {
        ((Tile *)p)->r = ((Tile *)p)->g = ((Tile *)p)->b = D_801391B8_fadeLevel * 255 / 30;
    }

    ((Tile *)p)->len = 3;
    ((Tile *)p)->code = 0x62;
    ((Tile *)p)->w = 0x180;
    ((Tile *)p)->x = 0;
    ((Tile *)p)->y = 0;
    ((Tile *)p)->h = 0x100;
    {
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)p << 8);
        setaddr24(p, t);
    }

    p += sizeof(Tile);
    ((Tpage *)p)->len = 1;
    ((Tpage *)p)->code = 0xE1000200 | tp;
    {
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)p << 8);
        setaddr24(p, t);
    }

    p += sizeof(Tpage);
    D_800EC410_game.prim = p;
    return 0;
}

s32 MonkeyBook_UploadPortrait_80138D7C(void) {
    RECT rect1;
    RECT rect2;
    u32 *p;
    u32 type;

    rect2.x = 0x1C0;
    rect2.y = 0xFD;
    rect2.w = 0x100;
    rect2.h = 1;
    rect1.x = 0x240;
    rect1.y = 0;
    rect1.w = 0x40;
    rect1.h = 0x80;

    p = (*(u32 **)&D_80139478_monkeyData);
    if (*p == 0x10) {
        p++;
        type = *p & 0xF;
        switch (type) {
        case 2:
            LoadImage2(&rect1, p + 4);
            break;
        case 8:
        case 9:
            p++;
            LoadImage2(&rect2, p + 3);
            p += (*p >> 2);
            LoadImage2(&rect1, p + 3);
            break;
        default:
            printf(D_80138EDC_strTimPmode, *p);
            break;
        }
    }

    DrawSync(0);
    return 0;
}
