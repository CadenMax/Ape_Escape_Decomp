// level_select.c: the level select (mode 9), 0x80136000-0x801389AC, LevelSelect_ClearScreen_80136000 ..
// Unused_SinCosNudge_80138918 in address order (15 functions). One of the developers' original files, recovered
// from the link layout: it opens the module, at its load address; it runs to the end of the module's code, where
// the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 1 of its function starts
// could begin an object unseen (16-aligned, no padding before it); the rodata order ties it to the functions
// before, so it is one file as far as the layout shows. The file name is ours: no string in the module names a
// source file. It builds in 2 parts (docs/build.md), because no single setting of this build reproduces the whole
// file: most of it with GCC 2.8.1 -O2 -G0 -mhard-float and gas; LevelSelect_ClearScreen_80136000: GCC 2.8.1 -O2 -G0
// with maspsx.
#include "ctx.h"
#include "inline_n.h"
#include "tag24.h"
#include "game.h"
#include "pad.h"

#define addPrim24MM(ot, prim) ({ u32 *_o = (u32 *)(ot); u32 _t = getaddr24(_o); setaddr24m(_o, (u32)(prim) << 8); setaddr24m(prim, _t); })

#define addPrim24M(ot, prim) ({ u32 *_o = (u32 *)(ot); u32 _t = getaddr24(_o); setaddr24m(_o, (u32)(prim) << 8); setaddr24(prim, _t); })

#define addPrim24Main(ot, prim) ({ u32 *_o = (u32 *)(ot); u32 _t = getaddr24(_o); setaddr24(_o, (u32)(prim) << 8); setaddr24(prim, _t); })

#define addPrimX(ot, prim) ({ void *_o = (ot); u32 _t = getaddr24(_o); setaddr24m(_o, (u32)(prim) << 8); setaddr24(prim, _t); })

#define PAD (D_800E53E0_pad.changed & D_800E53E0_pad.held)

typedef struct {
    short x;
    short y;
    short width;
    short height;
} Rect;

typedef struct { u32 w[4]; } Unk16;

typedef struct { u8 d[0x20]; } MainModel;

typedef struct {
    u8 pad0[0x18];
    u8 isbg;
    u8 pad19[0x5C - 0x19];
} DrawEnv;

typedef struct {
    DrawEnv draw;
    u8 disp[0x14];
    u32 ot[0x1001];
    u8 pad[4];
} DrawBuf;

typedef struct {
    u32 frame;
    u8 *prim;
    u32 *ot;
    s32 bufIdx;
    DrawBuf buf[2];
    u8 pad8100[0x8108 - 0x8100];
    u8 stageName[0x10];
    u8 pad8118[0x8128 - 0x8118];
    u16 gameMode;
} GameView;

typedef struct {
    s16 x, y;
    u16 clut, tpage;
    u32 *ot;
} TextState;

typedef struct {
    u8 unk0;                            // index into the era table's roomIds of the level's first room: LevelSelect_Update enters it (game.room = roomIds[firstRoom])
    u8 firstRoom;                       // index into the era table's roomIds of the level's first room: LevelSelect_Update enters it (game.room = roomIds[firstRoom]); index into the era table's roomIds of the level's first room
} Pair;

typedef struct {
    Pair pairs[4];            // per-level pairs
    u8 pad;
} MainStructA;

typedef struct {
    s16 pad[150];
    s16 roomIds[24];                    // also read as arr
} Blob;

typedef struct {
    u8 pad0[0x14C];
    s32 bestTime;
    u8 pad150[0x2C2 - 0x150];
    u16 debugText;
    u8 pad2C4[0x2D4 - 0x2C4];
    s8 selEra;
    s8 selStage;
    s8 selAdvance;
} GameHiView;

typedef struct {
    u8 pad0[0x168];
    u32 unk168;
} PadInfo;

typedef struct {
    u8 pad0[0x1C];
    s32 fogColour;
    s32 unk20;
    s32 fogScale;
    s32 fogStart;
    s32 unk2C;
} RoomGridView;

typedef struct {
    u16 off;
    u8 type;
    u8 pad;
} Entry;

typedef struct {
    u8 tag[3], len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad2;
    s16 x3, y3;
    u16 uv3, pad3;
} PolyFT4;

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut, w, h;
} Sprt;

typedef struct {
    u8 tag[3], len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u32 rgb1;
    s16 x1, y1;
} LineG2;

typedef struct {
    u8  pad_00[0x3C4];
    s16 clutOffset;                     // scratchpad draw block 0x1F8003C4
    s16 uvOffset;                       // scratchpad draw block 0x1F8003C6
    u8  pad_3C8[0x2C];
    u8  emitFlags;                      // scratchpad draw block 0x1F8003F4
} Scratch;

typedef struct { u8 pad[0xE]; u16 count; } Header;

typedef struct { Header *header; CVECTOR *colors; void *data; } Model;

typedef struct {
    u8 unk_00[0x4078];
} Obj4078;

typedef struct {
    s16 x, y;
    u16 clut, tpage;
    void *ot;
} UpdateTextState;

typedef struct {
    u8 tag[3];
    u8 len;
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
    u8 unk0[0xE];
    // volatile: keeps the load as lhu + sll/sra instead of lh; needed for the byte match
    volatile u16 coinTotal;             // Info.coinTotal of Stage_GetInfo_80097DEC: coins in the level (level table byte 3; levels 0x18-0x1D summed)
} AllCoinsPad;

typedef struct {
    u8 tag[3], len;
    u32 mode, color;
    s16 x, y;
    u8 u, v;
    u16 clut, w, h;
} Packet;

typedef struct {
    u8 tag[3], len;
    u32 color;
    s16 x, y;
} Dot;

typedef struct {
    u32 addr:24, len:8;
} Tag;

typedef struct {
    Tag ot[4096];
    u8 pad[0x78];
} DrawDotsDrawBuf;

extern Rect D_801389B0_clearRect; // {0, 0, 384, 512}
extern Unk16 D_801389B8;
extern TextState D_80139CD0_textCursor;
extern Game D_800EC410_game;
extern RoomGridView D_800EC060_roomGrid;
extern u8 D_80139B80_loadList[];
extern s32 D_80139BA0;
extern s32 D_80139BA4_selEra;
extern s32 D_80139BA8_selRoom;
extern s32 D_80139BAC_selStage;
extern s32 D_80139BB0_selStageAngle;
extern s32 D_80139BB4_slideX;
extern s32 D_80139BB8_slidePhase;
extern s32 D_80139BBC_menuState;
extern s32 D_80139BC0_statusBlinkTimer;
extern GameHiView D_800F4410_gameHi;
extern Pad D_800E53E0_pad;
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800E7DC0_projVerts;
extern MainStructA D_801398F4_eraStages[];
extern s8 D_80139958_stageNameIndex[][4];
extern Blob D_80138A00_eraTable[];
extern u8 D_801399C8_stageNames[];
extern u16 D_800AE9D0_rand1;
extern u8 D_80139BC4_cursorFlash;
extern s32 D_80139BC8_lastRoom;
extern u32 D_800E5548_padRepeat;
extern u8 D_801389E8_debugTitle[];
extern u8 D_801389F8_strFmtS[];
extern u8 D_80139B08_eraTitles[];
extern s8 D_80139988_unlockStages[];
extern s8 D_801399B4_finalGetStages[];
extern MATRIX D_800AF180_aspectMatrix;
extern Packet *D_800EC414_gamePrim;
extern u8 D_80139BD0_glyphWidths[];
extern u16 D_800AE9D2_rand2;

extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(int);
extern void ClearImage(Rect *, int, int, int);
extern void DrawSync(int);
extern void Mem_Init_8008C0FC(void);
extern void SetGeomScreen(s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Room_ApplyFog_80032418(void);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void VSync(s32);
extern void Vram_MoveList_80069148(void *);
extern MainModel *Mem_Smalloc_8008C17C(s32);
extern void RoomModel_Bind_80015C54(void *, void *);
extern void Model_BindRigid_80015D30(void *, void *);
extern void Sound_StopSEResetVolume_80086248(void);
extern void Player_Init_8003274C(void);
extern void Matrix_Identity_8004639C(MATRIX *m);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern void Vram_AnimateTextures_80069258(void);
extern void RotMatrixZ(s32, MATRIX *);
extern void RotMatrixY(s32, MATRIX *);
extern void RotMatrixX(s32, MATRIX *);
extern void RoomModel_Project_8001610C(void *a, MATRIX *m, MATRIX *n);
extern void Model_DrawFlags7_8001A434(u32 *, MATRIX *, void *);
extern s32 Math_StepToward_800463C4(s32, s32, s32);
extern s32 rcos(s32 arg0);
extern s32 rsin(s32 arg0);
extern s32 Room_Stage_80010CC0(s32);
extern void Stage_GetInfo_80097DEC(s32, void *);
extern void Hud_DrawTime_8005F9A8(s32, s32, s32);
extern s32 TimeAttack_RankTimes_80097F40(s32);
extern void Hud_DrawRankIcon_8005F6BC(s32, s32, s32, s32);
extern void SetDrawTPage(void *, s32, s32, s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void Save_StoreStageCursor_80095F2C(void);
extern void RotMatrix(void *a, MATRIX *m);
extern void CompMatrix(MATRIX *a, MATRIX *b, MATRIX *c);
extern void Model_EmitPrims_800180D8(void *a, void *b, MATRIX *c);
extern void Model_ProjectRigid_800161E0(void *a, MATRIX *m, MATRIX *n);
extern void Model_EnvMapUVsRigid_80016D80(void *a);
extern void Model_DrawEnvMap_8001CE74(void *a, MATRIX *m, void *c);
extern void Sound_StopAndUnload_800870A8(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void DebugText_SetPos_8008C4A0(s32, s32);
extern void DebugText_Printf_8008C7D0();
extern s32 LevelSelect_EntryKind_80097798(s32, s32);
extern s32 Save_StageStatus_80096660(s8);
extern s32 Save_RaceFlags_80096590(s32);
extern s32 Save_StageCoins_80098090(s32);
extern void VectorNormal(VECTOR *, VECTOR *);
extern s32 SquareRoot0(s32 arg0);
extern void ApplyMatrixLV(MATRIX *, VECTOR *, VECTOR *);
extern s32 VectorNormalSS(SVECTOR *a, SVECTOR *b);

void LevelSelect_DrawStageModel_8013759C(SVECTOR *pos, void *rot, Model *model, s32 shade);
void LevelSelect_DrawModel_801376F0(SVECTOR *pos, void *rot, Model *model, s32 shade);
void LevelSelect_DrawEnvMapModel_80137848(SVECTOR *pos, void *rot, void *model);
s32 LevelSelect_Update_8013792C(void);
s32 LevelSelect_IsUnlocked_801382B4(s32 era, s32 level);
void LevelSelect_ClearStatus_801383C8(s32 era, s32 level);
s32 LevelSelect_AllCoins_80138444(s32 era, s32 level);
void LevelSelect_LookAt_8013853C(SVECTOR *a, SVECTOR *b);
void LevelSelect_DrawText_801386DC(u8 *text);
u8 *LevelSelect_NthString_801387D8(u8 *p, s32 n);
s32 LevelSelect_TextWidth_80138808(u8 *str);

// ---- Main loop ------------------------------------------------------------

// Run first by LevelSelect_Main_8013606C: Gfx_InitBuffers, ResetGraph(1), clear VRAM (0,0)-(384,512) to
// black with ClearImage, then DrawSync(0). (SDK names from psyq_names.json.)
int LevelSelect_ClearScreen_80136000(void)
{
    Rect rectangle = D_801389B0_clearRect;

    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rectangle, 0, 0, 0);
    DrawSync(0);
    return 0;
}

// The level select's main loop (game mode 9): resets memory and the screen, loads and binds the model pack at
// 0x80154000, restores the cursor from Game.selEra / selStage, then each update reads the pad, swaps buffers, draws
// the rotating room model and side models, the era's level models on a ring, badges, the level name and a band of
// random-brightness horizontal lines (y 0x20-0x5B), and calls LevelSelect_Update_8013792C until it returns a negative code, which is
// turned into the next Game.gameMode. PCSX-Redux: LevelSelect_Update returns to 0x80137360, inside this loop.
s32 LevelSelect_Main_8013606C(void) {
    MATRIX m;
    SVECTOR sp30;
    SVECTOR sp38;
    SVECTOR sp40;
    Unk16 sp48;
    SVECTOR sp58;
    SVECTOR sp60;
    SVECTOR sp68;
    SVECTOR sp70;
    s32 sz0;
    s32 sz1;
    s32 speed;
    u8 *base;
    Entry *e;
    MainModel *models;
    MainModel *mp;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 ang;
    s32 fp;

    s32 w;
    s32 h;
    s32 res;
    s32 ret;
    s32 id;
    u8 *s;
    PolyFT4 *p;
    LineG2 *l;
    u32 *ot;
    u32 r;
    Sprt *spA;
    s32 w2;
    s32 h2;
    PolyFT4 *p2;
    u32 *ot3;
    u32 *ot2;

    // sp48 is never read, but the original performs this copy; needed for the byte match
    sp48 = D_801389B8;
    Mem_Init_8008C0FC();
    LevelSelect_ClearScreen_80136000();
    D_80139CD0_textCursor.clut = 0x3F63;
    D_80139CD0_textCursor.tpage = 0x26;
    ((GameView *)&D_800EC410_game)->buf[1].draw.isbg = 1;
    ((GameView *)&D_800EC410_game)->buf[0].draw.isbg = 1;
    ((GameView *)&D_800EC410_game)->bufIdx = 0;
    SetGeomScreen(0xA4);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060_roomGrid.fogScale = 0;
    D_800EC060_roomGrid.fogStart = 0x1000;
    D_800EC060_roomGrid.unk2C = 0x1000;
    D_800EC060_roomGrid.fogColour = 0;
    Room_ApplyFog_80032418();
    Load_StartList_80011194(D_80139B80_loadList);

    while (Load_Poll_800116C0() >= 0) {
        Cd_Manage_800125B8();
        VSync(2);
    }

    Vram_MoveList_80069148(0);
    base = (u8 *)0x80154000;
    n = *base;
    models = Mem_Smalloc_8008C17C(n << 5);

    for (i = 1; i <= n; i++) {
        e = &((Entry *)base)[i];
        switch (e->type) {
        case 2:
            RoomModel_Bind_80015C54(&models[i - 1], base + e->off * 4);
            break;
        case 1:
            Model_BindRigid_80015D30(&models[i - 1], base + e->off * 4);
            break;
        case 0xE:
            Vram_MoveList_80069148(base + e->off * 4);
            break;
        }
    }

    // p is reloaded before use; this dead load is needed for the byte match (register allocation)
    p = (PolyFT4 *)((GameView *)&D_800EC410_game)->prim;
    ang = 0;
    speed = 0x10;
    fp = 0;
    D_80139BA0 = 0;
    D_80139BA8_selRoom = 0;
    D_80139BBC_menuState = 3;
    D_80139BA4_selEra = D_800F4410_gameHi.selEra;
    D_80139BAC_selStage = D_800F4410_gameHi.selStage;
    D_80139BB0_selStageAngle = -D_800F4410_gameHi.selStage << 9;
    D_800F4410_gameHi.debugText |= 2;
    Sound_StopSEResetVolume_80086248();
    Player_Init_8003274C();
    Matrix_Identity_8004639C(&D_800E7980_viewMatrix);

    while (1) {
        // Dead stores that never reach the output: they make loop.c hoist
        // %hi(D_800EC410_game) and &D_800EC410_game.buf[0].ot (from the pre-loop
        // D_800EC410_game pointer) ahead of D_800F4410_gameHi, which sets the original
        // preheader schedule and its v1 lo_sum. Needed for the byte match
        // (without them the lo_sum lands in v0).
        ot = (u32 *)((GameView *)&D_800EC410_game);
        ot = ((GameView *)&D_800EC410_game)->buf[0].ot + i;
        Pad_Update_80013254(2);

        if (D_800F4410_gameHi.selAdvance != 0) {
            D_800F4410_gameHi.selAdvance = 0;
            ((PadInfo *)&D_800E53E0_pad)->unk168 |= 0x2000;
        }

        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();
        sp58.vy = 0;
        sp58.vx = 0;
        sp58.vz = 0xA40;
        sp60.vz = 0;
        sp60.vx = 0;
        sp60.vy = 0;
        LevelSelect_LookAt_8013853C(&sp60, &sp58);

        if (D_80139BBC_menuState != 1) {
            Vram_AnimateTextures_80069258();
            SetGeomScreen(0xA4);
            Matrix_Identity_8004639C(&m);
            RotMatrixZ(ang / 8, &m);
            RotMatrixY(ang / 8, &m);
            RotMatrixX(ang / 8, &m);
            RoomModel_Project_8001610C(models, &m, &D_800E7DC0_projVerts);
            Model_DrawFlags7_8001A434(&((GameView *)&D_800EC410_game)->buf[((GameView *)&D_800EC410_game)->bufIdx].ot[0xFFF], &D_800E7DC0_projVerts, models);
            SetGeomScreen(0x520);
            sp38.vx = -0x2EE;
            sp38.vy = -0x1CC;
            sp38.vz = 0x1EA0;
            sp40.vx = 0;
            sp40.vy = ang;
            sp40.vz = 0;
            LevelSelect_DrawModel_801376F0(&sp38, (void *)&sp40, (Model *)&models[8], 0x1000);
            sp38.vx = -0x2EE;
            sp38.vy = -0x1CC;
            sp38.vz = 0x1EA0;
            sp40.vx = 0;
            sp40.vy = 0;

            if (D_80139BB4_slideX == 0) {
                speed = Math_StepToward_800463C4(speed, 0x10, 0x20);
                ang += speed;
            } else {
                speed = Math_StepToward_800463C4(speed, 0xF0, 0x20);
                ang += speed;
            }

            sp40.vz = ang;
            LevelSelect_DrawModel_801376F0(&sp38, (void *)&sp40, (Model *)&models[7], 0x1000);
            sp38.vx = -0x2EE;
            sp38.vy = -0x1CC;
            sp38.vz = 0x1EA0;
            sp40.vx = ang * 2;
            sp40.vy = ang * 3;
            sp40.vz = ang;
            ((void (*)(SVECTOR *, SVECTOR *, void *, s32))LevelSelect_DrawEnvMapModel_80137848)(&sp38, &sp40, &models[2], 0x1000);
            sp38.vx = 0x2EE;
            sp38.vy = -0x230;
            sp38.vz = 0x1EA0;
            sp40.vx = 0;
            sp40.vy = -ang;
            sp40.vz = 0;
            LevelSelect_DrawModel_801376F0(&sp38, (void *)&sp40, (Model *)&models[5], 0x1000);
            sp38.vx = 0x2EE;
            sp38.vy = -0x168;
            sp38.vz = 0x1EA0;
            sp40.vx = 0;
            sp40.vy = -ang;
            sp40.vz = 0;
            LevelSelect_DrawModel_801376F0(&sp38, (void *)&sp40, (Model *)&models[6], 0x1000);
            sp38.vx = 0x2EE;
            sp38.vy = -0x1CC;
            sp38.vz = 0x1EA0;
            sp40.vx = 0;
            sp40.vy = ang;
            sp40.vz = 0;
            LevelSelect_DrawModel_801376F0(&sp38, (void *)&sp40, (Model *)&models[4], 0x1000);
            SetGeomScreen(0xA4);

            if (D_80139BAC_selStage == 0 && D_80139BA4_selEra != 0 && D_80139BA4_selEra != 9) {
                sp38.vx = -0x60C;
                sp38.vy = 0x320;
                sp38.vz = (rcos(((GameView *)&D_800EC410_game)->frame << 4) >> 4) + 0x800;
                sp40.vx = 0;
                sp40.vy = 0x800;
                sp40.vz = 0;
                LevelSelect_DrawModel_801376F0(&sp38, (void *)&sp40, (Model *)&models[1], 0x1000);
            }

            if (D_80139BAC_selStage == D_801398F4_eraStages[D_80139BA4_selEra].pairs[0].unk0 - 1 && D_80139BA4_selEra < 10 && LevelSelect_IsUnlocked_801382B4(D_80139BA4_selEra + 1, 0)) {
                sp38.vx = 0x60C;
                sp38.vy = 0x320;
                sp38.vz = (rcos(((GameView *)&D_800EC410_game)->frame << 4) >> 4) + 0x800;
                sp40.vx = 0;
                sp40.vy = 0;
                sp40.vz = 0;
                LevelSelect_DrawModel_801376F0(&sp38, (void *)&sp40, (Model *)&models[1], 0x1000);
            }

            sp68.vy = 0;
            sp68.vx = 0;
            sp68.vz = 0xA40;
            sp70.vz = 0;
            sp70.vx = 0;
            sp70.vy = fp;
            LevelSelect_LookAt_8013853C(&sp70, &sp68);

            if (D_80139BA4_selEra == 7 && D_80139BAC_selStage == 2) {
                if (fp < -0x577) {
                    fp = -0x578;
                } else {
                    fp -= 0x32;
                }
            } else if (fp >= 0) {
                fp = 0;
            } else {
                fp += 0x32;
            }

            if (D_80139958_stageNameIndex[D_80139BA4_selEra][0] >= 0) {
                mp = &models[D_80139958_stageNameIndex[D_80139BA4_selEra][0] + 9];
            } else {
                mp = &models[4];
            }

            if (D_80139BB0_selStageAngle < (-D_80139BAC_selStage << 9) - 0x80) {
                D_80139BB0_selStageAngle += 0x80;
            } else if ((-D_80139BAC_selStage << 9) + 0x80 < D_80139BB0_selStageAngle) {
                D_80139BB0_selStageAngle -= 0x80;
            } else {
                D_80139BB0_selStageAngle = -D_80139BAC_selStage << 9;
            }

            for (i = 0; i < D_801398F4_eraStages[D_80139BA4_selEra].pairs[0].unk0; i++) {
                sp38.vx = D_80139BB4_slideX + (rsin(D_80139BB0_selStageAngle + (i << 9)) >> 1);
                sp38.vy = (rcos(D_80139BB0_selStageAngle + (i << 9)) >> 2) - 0x12C;
                sp38.vz = 0xED8 - (rcos(D_80139BB0_selStageAngle + (i << 9)) >> 1);
                sp40.vx = 0x80;
                sp40.vy = -(u16)((GameView *)&D_800EC410_game)->frame * 8;
                sp40.vz = 0;
                LevelSelect_DrawStageModel_8013759C(&sp38, (void *)&sp40, (Model *)&mp[i], LevelSelect_IsUnlocked_801382B4(D_80139BA4_selEra, i) ? 0x1000 : 0x200);
                k = ((s32 (*)(s32, s32))LevelSelect_ClearStatus_801383C8)(D_80139BA4_selEra, i);
                if (k == 1 || (k == 2 && ((((GameView *)&D_800EC410_game)->frame / 15) & 1))) {
                    p = (PolyFT4 *)((GameView *)&D_800EC410_game)->prim;
                    sp38.vz = 0;
                    sp38.vx = 0;
                    sp38.vy = -0x400;
                    ot2 = ((GameView *)&D_800EC410_game)->buf[((GameView *)&D_800EC410_game)->bufIdx].ot;
                    gte_ldv0(&sp38);
                    gte_rtps();
                    p->len = 9;
                    p->code = 0x2D;
                    gte_stsxy(&sp38);
                    gte_stsz(&sz0);

                    switch (k) {
                    case 1:
                        w = 0xE6A0 / sz0;
                        h = 0x6680 / sz0;
                        p->x0 = sp38.vx - w;
                        p->y0 = sp38.vy;
                        p->x1 = sp38.vx + w;
                        p->y1 = sp38.vy;
                        p->x2 = sp38.vx - w;
                        p->y2 = sp38.vy + h;
                        p->x3 = sp38.vx + w;
                        p->y3 = sp38.vy + h;
                        p->uv1 = 0x47;
                        p->uv2 = 0xF00;
                        p->uv3 = 0xF47;
                        p->uv0 = 0;
                        p->clut = 0x3763;
                        break;
                    case 2:
                        w = 0xE6A0 / sz0;
                        h = 0x6680 / sz0;
                        p->x0 = sp38.vx - w;
                        p->y0 = sp38.vy;
                        p->x1 = sp38.vx + w;
                        p->y1 = sp38.vy;
                        p->x2 = sp38.vx - w;
                        p->y2 = sp38.vy + h;
                        p->x3 = sp38.vx + w;
                        p->y3 = sp38.vy + h;
                        p->uv0 = 0x1000;
                        p->uv1 = 0x1047;
                        p->uv2 = 0x1F00;
                        p->uv3 = 0x1F47;
                        p->clut = 0x3763;
                        break;
                    }

                    p->tpage = 0x27;
                    addPrim24Main(ot2, p);
                    p++;
                    ((GameView *)&D_800EC410_game)->prim = (u8 *)p;
                }

                if (LevelSelect_AllCoins_80138444(D_80139BA4_selEra, i)) {
                    p2 = (PolyFT4 *)((GameView *)&D_800EC410_game)->prim;
                    sp38.vz = 0;
                    sp38.vx = 0;
                    sp38.vy = -0x200;
                    ot3 = ((GameView *)&D_800EC410_game)->buf[((GameView *)&D_800EC410_game)->bufIdx].ot;
                    gte_ldv0(&sp38);
                    gte_rtps();
                    p2->len = 9;
                    p2->code = 0x2D;
                    gte_stsxy(&sp38);
                    gte_stsz(&sz1);
                    w2 = 0x6BA0 / sz1;
                    h2 = 0xC2C0 / sz1;
                    p2->x0 = sp38.vx - w2;
                    p2->y0 = sp38.vy;
                    p2->x1 = sp38.vx + w2;
                    p2->y1 = sp38.vy;
                    p2->x2 = sp38.vx - w2;
                    p2->y2 = sp38.vy + h2;
                    p2->x3 = sp38.vx + w2;
                    p2->y3 = sp38.vy + h2;
                    p2->uv0 = 0x6080;
                    p2->uv1 = 0x60A0;
                    p2->uv2 = 0x7F80;
                    p2->uv3 = 0x7FA0;
                    p2->clut = 0x7177;
                    p2->tpage = 0x3D;
                    addPrim24Main(ot3, p2);
                    p2++;
                    ((GameView *)&D_800EC410_game)->prim = (u8 *)p2;
                }
            }

            i = D_80139958_stageNameIndex[D_80139BA4_selEra][D_80139BAC_selStage];
            if (i != -1) {
                s = LevelSelect_NthString_801387D8(D_801399C8_stageNames, i);
                w = LevelSelect_TextWidth_80138808(s);
                D_80139CD0_textCursor.x = 0xC0 - w / 2;
                D_80139CD0_textCursor.y = 0x40;
                D_80139CD0_textCursor.clut = 0x3F63;
                D_80139CD0_textCursor.ot = ((GameView *)&D_800EC410_game)->buf[((GameView *)&D_800EC410_game)->bufIdx].ot;
                LevelSelect_DrawText_801386DC(s);
            }

            switch (D_80139BB8_slidePhase) {
            case -1:
                D_80139BB4_slideX -= 0x320;
                if (D_80139BB4_slideX < -0x1F40) {
                    D_80139BAC_selStage = 0;
                    D_80139BB0_selStageAngle = 0;
                    D_80139BB4_slideX = 0x1F40;
                    D_80139BB8_slidePhase = -2;
                    D_80139BA4_selEra = (D_80139BA4_selEra + 1) % 11;
                }
                break;
            case -2:
                D_80139BB4_slideX -= 0x320;
                if (D_80139BB4_slideX < 0) {
                    D_80139BB4_slideX = 0;
                    D_80139BB8_slidePhase = 0;
                }
                break;
            case 1:
                D_80139BB4_slideX += 0x320;
                if (D_80139BB4_slideX > 0x1F40) {
                    D_80139BA4_selEra = (D_80139BA4_selEra + 10) % 11;
                    D_80139BAC_selStage = D_801398F4_eraStages[D_80139BA4_selEra].pairs[0].unk0 - 1;
                    D_80139BB4_slideX = -0x1F40;
                    D_80139BB8_slidePhase = 2;
                    D_80139BB0_selStageAngle = -D_80139BAC_selStage << 9;
                }
                break;
            case 2:
                D_80139BB4_slideX += 0x320;
                if (D_80139BB4_slideX > 0) {
                    D_80139BB4_slideX = 0;
                    D_80139BB8_slidePhase = 0;
                }
                break;
            }

            spA = (Sprt *)((GameView *)&D_800EC410_game)->prim;
            spA->mode = 0xE1000207;
            spA->len = 5;
            spA->code = 0x65;
            spA->x = 0xCA;
            spA->y = 0xB4;
            spA->u = 0x80;
            spA->v = ((((GameView *)&D_800EC410_game)->frame >> 2) % 3 << 6) + 0x40;
            spA->w = 0x80;
            spA->h = 0x40;
            spA->clut = 0x7F27;
            addPrim24MM(((GameView *)&D_800EC410_game)->ot, spA);
            spA++;
            spA->mode = 0xE1000219;
            spA->x = 0xBC;
            spA->v = 0xC0;
            spA->w = 0xC0;
            spA->len = 5;
            spA->code = 0x65;
            spA->y = 0xB4;
            spA->u = 0;
            spA->h = 0x40;
            spA->clut = 0x7F67;
            addPrim24MM(((GameView *)&D_800EC410_game)->ot, spA);
            spA++;
            ((GameView *)&D_800EC410_game)->prim = (u8 *)spA;
            res = Room_Stage_80010CC0(D_80138A00_eraTable[D_80139BA4_selEra].roomIds[D_801398F4_eraStages[D_80139BA4_selEra].pairs[D_80139BAC_selStage].firstRoom]);
            Stage_GetInfo_80097DEC(res, (void *)0x1F800000);
            D_800F4410_gameHi.bestTime = *(s32 *)0x1F800000;

            if (((s32 (*)(s32, s32))LevelSelect_ClearStatus_801383C8)(D_80139BA4_selEra, D_80139BAC_selStage) == 2 && res != 0x1E) {
                if (((*(u32 *)&D_80139BC0_statusBlinkTimer)++ >> 6) & 1) {
                    Sprt *sp;
                    sp = (Sprt *)((GameView *)&D_800EC410_game)->prim;
                    sp->mode = 0xE1000227;
                    sp->code = 0x67;
                    sp->y = 0xAC;
                    sp->x = 0x10;
                    sp->len = 5;
                    sp->w = 0x80;
                    sp->h = 0x40;
                    sp->clut = 0x3623;
                    sp->u = 0;
                    sp->v = 0x40;
                    addPrim24M(((GameView *)&D_800EC410_game)->ot, sp);
                    sp++;
                    ((GameView *)&D_800EC410_game)->prim = (u8 *)sp;
                } else {
                    Sprt *sp;
                    sp = (Sprt *)((GameView *)&D_800EC410_game)->prim;
                    sp->mode = 0xE1000227;
                    sp->code = 0x67;
                    sp->x = 0x28;
                    sp->y = 0xBA;
                    sp->w = 0x48;
                    sp->h = 0x20;
                    sp->clut = 0x3023;
                    sp->u = 0x60;
                    sp->len = 5;
                    sp->v = 0x10;
                    addPrim24M(((GameView *)&D_800EC410_game)->ot, sp);
                    sp++;
                    ((GameView *)&D_800EC410_game)->prim = (u8 *)sp;
                    Hud_DrawTime_8005F9A8(0x2C, 0xD4, D_800F4410_gameHi.bestTime);
                    Hud_DrawRankIcon_8005F6BC(0x18, 0xC4, D_800F4410_gameHi.bestTime, TimeAttack_RankTimes_80097F40(res));
                }
            }

            ot = &((GameView *)&D_800EC410_game)->buf[((GameView *)&D_800EC410_game)->bufIdx].ot[1];
            l = (LineG2 *)((GameView *)&D_800EC410_game)->prim;

            for (j = 0x20; j < 0x5C; j++) {
                r = (u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) & 0x7F00;
                *(u32 *)&l->r0 = 0;
                l->rgb1 = r;
                l->len = 4;
                l->code = 0x52;
                l->x0 = 0;
                l->y0 = j;
                l->x1 = 0xC0;
                l->y1 = j;
                addPrim24Main(ot, l);
                l++;
                *(u32 *)&l->r0 = r;
                l->rgb1 = 0;
                l->len = 4;
                l->code = 0x52;
                l->x0 = 0xC1;
                l->y0 = j;
                l->x1 = 0x180;
                l->y1 = j;
                addPrim24Main(ot, l);
                l++;
            }

            SetDrawTPage(l, 0, 1, 0);
            addPrim24Main(ot, l);
            ((GameView *)&D_800EC410_game)->prim = (u8 *)l + 8;
        }

        ret = LevelSelect_Update_8013792C();
        if (ret < 0) {
            break;
        }

        DrawSync(0);
        VSync(2);
        ((GameView *)&D_800EC410_game)->frame++;
        PutDispEnv(((GameView *)&D_800EC410_game)->buf[((GameView *)&D_800EC410_game)->bufIdx].disp);
        PutDrawEnv(&((GameView *)&D_800EC410_game)->buf[((GameView *)&D_800EC410_game)->bufIdx].draw);
        DrawOTag(&((GameView *)&D_800EC410_game)->buf[((GameView *)&D_800EC410_game)->bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
    }

    {
        u8 *str = LevelSelect_NthString_801387D8(D_801399C8_stageNames, D_80139958_stageNameIndex[D_80139BA4_selEra][D_80139BAC_selStage]);
        s32 c;
        for (c = 0; c < 0x10; c++) {
            ((GameView *)&D_800EC410_game)->stageName[c] = str[c];
        }
    }

    DrawSync(0);
    VSync(0);

    switch (ret) {
    case -2:
        ((GameView *)&D_800EC410_game)->gameMode = 0xB;
        break;
    case -1:
        ((GameView *)&D_800EC410_game)->gameMode = 0;
        break;
    case -3:
        ((GameView *)&D_800EC410_game)->gameMode = 8;
        break;
    case -4:
        ((GameView *)&D_800EC410_game)->gameMode = 0xA;
        break;
    case -8:
        ((GameView *)&D_800EC410_game)->gameMode = 0x12;
        break;
    case -6:
        ((GameView *)&D_800EC410_game)->gameMode = 0x10;
        break;
    case -7:
        ((GameView *)&D_800EC410_game)->gameMode = 0xD;
        break;
    }

    Save_StoreStageCursor_80095F2C();
    return 0;
}

// ---- Models ---------------------------------------------------------------

// Draws a lit model at `pos` with rotation `rot`; shade scales its vertex
// colours through the GTE (0x1000 = full; LevelSelect_Main passes 0x200 to DrawStageModel
// to dim locked levels, 0x1000 everywhere else). LevelSelect_DrawStageModel_8013759C and
// LevelSelect_DrawModel_801376F0 differ only in the byte written to scratchpad 0x1F8003F4
// (0 vs 1), the model emitters' flags byte (bit 1 is tested by every Model_Emit*).
void LevelSelect_DrawStageModel_8013759C(SVECTOR *pos, void *rot, Model *model, s32 shade) {
    MATRIX m;
    Scratch *sp = (Scratch *)0x1F800000;

    void *data = model->data;
    s32 count, i;
    CVECTOR *colors;
    CVECTOR *dst = (CVECTOR *)0x1F800000;

    sp->emitFlags = 0;
    sp->uvOffset = 0;
    sp->clutOffset = 0;
    Matrix_Identity_8004639C(&m);
    m.t[2] = pos->vz;
    m.t[0] = pos->vx;
    m.t[1] = pos->vy;
    RotMatrix(rot, &m);
    CompMatrix(&D_800E7980_viewMatrix, &m, &m);
    RoomModel_Project_8001610C(model, &m, &D_800E7DC0_projVerts);
    count = model->header->count;
    colors = model->colors;

    for (i = 0; i < count; i++) {
        gte_ldirv(shade, 0, 0);
        gte_ldrgb(&colors[i]);
        gte_cc();
        gte_strgb(&dst[i]);
    }

    Model_EmitPrims_800180D8(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, data, &D_800E7DC0_projVerts);
}

// Draws a lit model at `pos` with rotation `rot`; shade scales its vertex
// colours through the GTE (0x1000 = full; LevelSelect_Main passes 0x200 to DrawStageModel
// to dim locked levels, 0x1000 everywhere else). LevelSelect_DrawStageModel_8013759C and
// LevelSelect_DrawModel_801376F0 differ only in the byte written to scratchpad 0x1F8003F4
// (0 vs 1), the model emitters' flags byte (bit 1 is tested by every Model_Emit*).
void LevelSelect_DrawModel_801376F0(SVECTOR *pos, void *rot, Model *model, s32 shade) {
    MATRIX m;
    Scratch *sp = (Scratch *)0x1F800000;

    void *data = model->data;
    s32 count, i;
    CVECTOR *colors;
    CVECTOR *dst = (CVECTOR *)0x1F800000;

    sp->emitFlags = 1;
    sp->uvOffset = 0;
    sp->clutOffset = 0;
    Matrix_Identity_8004639C(&m);
    m.t[2] = pos->vz;
    m.t[0] = pos->vx;
    m.t[1] = pos->vy;
    RotMatrix(rot, &m);
    CompMatrix(&D_800E7980_viewMatrix, &m, &m);
    RoomModel_Project_8001610C(model, &m, &D_800E7DC0_projVerts);
    count = model->header->count;
    colors = model->colors;

    for (i = 0; i < count; i++) {
        gte_ldirv(shade, 0, 0);
        gte_ldrgb(&colors[i]);
        gte_cc();
        gte_strgb(&dst[i]);
    }

    Model_EmitPrims_800180D8(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, data, &D_800E7DC0_projVerts);
}

// Like LevelSelect_DrawModel_801376F0 but draws through a different main-EXE path
// (Model_ProjectRigid_800161E0 / Model_DrawEnvMap_8001CE74); LevelSelect_Main draws models[2] with it.
void LevelSelect_DrawEnvMapModel_80137848(SVECTOR *pos, void *rot, void *model) {
    MATRIX m;
    Scratch *sp = (Scratch *)0x1F800000;

    sp->emitFlags = 1;
    sp->uvOffset = 0;
    sp->clutOffset = 0;
    Matrix_Identity_8004639C(&m);
    m.t[2] = pos->vz;
    m.t[0] = pos->vx;
    m.t[1] = pos->vy;
    RotMatrix(rot, &m);
    CompMatrix(&D_800E7980_viewMatrix, &m, &m);
    Model_ProjectRigid_800161E0(model, &m, &D_800E7DC0_projVerts);
    Model_EnvMapUVsRigid_80016D80(model);
    Model_DrawEnvMap_8001CE74(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, model);
}

// D_80138A00_eraTable: 11 records of 0x15C bytes. From the data: char name[12]
// ("MESOZOIC", "CENOZOIC", ... "ETC"), then char rooms[24][12] (internal room
// names such as "JUNGLE1"), then s16 roomIds[24] at +0x12C, ended by -2.
// D_801398F4_eraStages: per era, byte 0 = number of levels, then {first room, room count}
// per level; pairs[k].firstRoom below is level k's first room.

// ---- Input ----------------------------------------------------------------

// Per-frame input and state step of the level select, called by the module's
// main loop (LevelSelect_Main_8013606C). Returns 0 to keep running, or a negative
// code that LevelSelect_Main_8013606C turns into the next game mode.
//
// D_80139BBC_menuState:
//   0  debug era picker: "SELECT MENU" and the 11 era codes printed in a 3x4
//      grid; d-pad moves, Start picks, L2+R2 exits (-1).
//   1  returns -2 once main's Load_Poll_800116C0 goes negative.
//      Nothing in this module sets 0 or 1: LevelSelect_Main_8013606C starts in state 3.
//   3  the level select: draws the era title (eras 0-9), then Triangle/Square back out
//      (-7), Circle/Cross pick the level (Start only when LevelSelect_EntryKind_80097798
//      returns 3, Time Attack, and the room is not 0x57), Left/Right step between
//      levels and past the ends change era, L1/R1 change era.
// Buttons use the standard PS1 pad bits (0x10 Triangle, 0x20 Circle, 0x40 Cross,
// 0x80 Square, 0x800 Start, 0x1000 Up, 0x2000 Right, 0x4000 Down, 0x8000 Left,
// 1 L2, 2 R2, 4 L1, 8 R1). D_800E5548_padRepeat is Pad.repeat: newly pressed plus d-pad auto-repeat.
// Menu sounds: Sound_PlaySE 0 = cursor move, 2 = debug pick, 3 = confirm,
// 1 = back, 0xB = era change. D_80139BB8_slidePhase / D_80139BB4_slideX drive the sideways
// slide when the era changes (LevelSelect_Main_8013606C animates it).
s32 LevelSelect_Update_8013792C(void) {
    u32 pad;
    s32 i;
    s32 t;
    s32 r;
    u8 *s;
    s32 idx;
    s32 u;
    Obj4078 *ot;
    Game *gc;

    switch (D_80139BBC_menuState) {
    case 0:
        if ((PAD & 3) == 3) {
            Sound_StopAndUnload_800870A8(0);
            return -1;
        }

        if (PAD & 0x800) {
            Sound_PlaySE_800878D0(2);

            if (D_80139BA4_selEra < 0xB) {
                D_80139BBC_menuState = 3;
                D_80139BA8_selRoom = 0;
                D_80139BC8_lastRoom = 0;

                while (1) { // lastRoom ends on the era's last roomIds index; nothing reads it afterwards

                    if (D_80138A00_eraTable[D_80139BA4_selEra].roomIds[D_80139BC8_lastRoom] == -2) {
                        D_80139BC8_lastRoom--;
                        break;
                    }

                    D_80139BC8_lastRoom++;
                }
            }
        } else if (PAD & 0x4000) {
            Sound_PlaySE_800878D0(0);
            D_80139BC4_cursorFlash = 8;
            D_80139BA4_selEra += 3;
            if (D_80139BA4_selEra >= 0xB) {
                D_80139BA4_selEra %= 3;
            }
        } else if (PAD & 0x1000) {
            Sound_PlaySE_800878D0(0);
            D_80139BC4_cursorFlash = 8;
            D_80139BA4_selEra -= 3;
            if (D_80139BA4_selEra < 0) {
                D_80139BA4_selEra = (D_80139BA4_selEra + 3) % 3 + 9;
                if (D_80139BA4_selEra >= 0xB) {
                    D_80139BA4_selEra = (D_80139BA4_selEra - 9) + 6;
                }
            }
        } else if (PAD & 0x8004) {
            Sound_PlaySE_800878D0(0);
            D_80139BC4_cursorFlash = 8;
            D_80139BA4_selEra = (D_80139BA4_selEra / 3) * 3 + (D_80139BA4_selEra + 2) % 3;
            if (D_80139BA4_selEra >= 0xB) {
                D_80139BA4_selEra = 0xA;
            }
        } else if (PAD & 0x2008) {
            Sound_PlaySE_800878D0(0);
            D_80139BC4_cursorFlash = 8;
            D_80139BA4_selEra = (D_80139BA4_selEra / 3) * 3 + (D_80139BA4_selEra + 4) % 3;
            if (D_80139BA4_selEra >= 0xB) {
                D_80139BA4_selEra = 0xA;
            }
        }
draw:
        DebugText_SetPos_8008C4A0(0x82, 0xA);
        DebugText_Printf_8008C7D0(D_801389E8_debugTitle);

        for (i = 0; i < 0xB; i++) {
            if (i == D_80139BA4_selEra) {
                t = 5 - D_80139BC4_cursorFlash;
            } else {
                t = 0;
            }

            // u is never read; the assignment in the argument is needed for the byte match
            DebugText_SetPos_8008C4A0((i % 3) * 80 + (u = t / 2 + 0x82), (i / 3) * 15 + 0x1C);
            DebugText_Printf_8008C7D0(D_801389F8_strFmtS, &D_80138A00_eraTable[i]);
        }

        ((PolyG4 *)D_800EC410_game.prim)->len = 8;
        ((PolyG4 *)D_800EC410_game.prim)->code = 0x38;
        ((PolyG4 *)D_800EC410_game.prim)->code |= 2;
        ((PolyG4 *)D_800EC410_game.prim)->x0 = (D_80139BA4_selEra % 3) * 80 + 0x7C;
        ((PolyG4 *)D_800EC410_game.prim)->y0 = (D_80139BA4_selEra / 3) * 15 + 0x1E;
        ((PolyG4 *)D_800EC410_game.prim)->x1 = (D_80139BA4_selEra % 3) * 80 + 0xBA;
        ((PolyG4 *)D_800EC410_game.prim)->y1 = (D_80139BA4_selEra / 3) * 15 + 0x1E;
        ((PolyG4 *)D_800EC410_game.prim)->x2 = (D_80139BA4_selEra % 3) * 80 + 0x7C;
        ((PolyG4 *)D_800EC410_game.prim)->y2 = (D_80139BA4_selEra / 3) * 15 + 0x25;
        ((PolyG4 *)D_800EC410_game.prim)->x3 = (D_80139BA4_selEra % 3) * 80 + 0xBA;
        ((PolyG4 *)D_800EC410_game.prim)->y3 = (D_80139BA4_selEra / 3) * 15 + 0x25;
        ((PolyG4 *)D_800EC410_game.prim)->r0 = 0xF5;
        ((PolyG4 *)D_800EC410_game.prim)->g0 = 0xDC;
        ((PolyG4 *)D_800EC410_game.prim)->b0 = 0xC8;
        ((PolyG4 *)D_800EC410_game.prim)->r1 = 0xE6;
        ((PolyG4 *)D_800EC410_game.prim)->g1 = 0x46;
        ((PolyG4 *)D_800EC410_game.prim)->b1 = 0x28;
        ((PolyG4 *)D_800EC410_game.prim)->r2 = 0xC4;
        ((PolyG4 *)D_800EC410_game.prim)->g2 = 0x46;
        ((PolyG4 *)D_800EC410_game.prim)->b2 = 0x3C;
        ((PolyG4 *)D_800EC410_game.prim)->r3 = 0x5F;
        ((PolyG4 *)D_800EC410_game.prim)->g3 = 0xA;
        ((PolyG4 *)D_800EC410_game.prim)->b3 = 8;
        addPrimX(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800EC410_game.prim);
        D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x24;
        D_80139BC4_cursorFlash >>= 1;
        break;
    case 1:
        if (Load_Poll_800116C0() < 0) {
            return -2;
        }
        break;
    case 3:
        if (D_80139BA4_selEra < 0xA) {
            s = LevelSelect_NthString_801387D8(D_80139B08_eraTitles, D_80139BA4_selEra);
            D_80139CD0_textCursor.x = 0xC0 - LevelSelect_TextWidth_80138808(s) / 2;
            D_80139CD0_textCursor.y = 0x2B;
            D_80139CD0_textCursor.clut = 0x3FA3;
            D_80139CD0_textCursor.ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
            LevelSelect_DrawText_801386DC(s);
        }

        if (D_80139BB8_slidePhase != 0) {
            break;
        }

        switch (D_800E5548_padRepeat) {
        case 0x80:
        case 0x10:
            Sound_StopAndUnload_800870A8(1);
            Sound_PlaySE_800878D0(1);
            return -7;
        case 0x20:
        case 0x40:
        case 0x800:
            if (D_80139958_stageNameIndex[D_80139BA4_selEra][D_80139BAC_selStage] == -1) {
                break;
            }

            idx = D_801398F4_eraStages[D_80139BA4_selEra].pairs[D_80139BAC_selStage].firstRoom;
            // room id of the chosen level's first room
            D_800EC410_game.room = D_80138A00_eraTable[D_80139BA4_selEra].roomIds[idx];
            D_80139BA8_selRoom = idx; // an index into roomIds, not a room id; never read
            r = LevelSelect_EntryKind_80097798(D_80138A00_eraTable[D_80139BA4_selEra].roomIds[idx], D_800E53E0_pad.repeat);

            if (D_800E53E0_pad.repeat == 0x800) {
                if (r != 3) {
                    break;
                }

                if (D_800EC410_game.room == 0x57) {
                    break;
                }
            }

            Sound_StopAndUnload_800870A8(1);
            Sound_PlaySE_800878D0(3);
            // remembered cursor: LevelSelect_Main_8013606C restores it from the same
            // address (0x800F46E4 / 0x800F46E5) the next time it opens
            D_800EC410_game.selEra = D_80139BA4_selEra;
            D_800EC410_game.selStage = D_80139BAC_selStage;
            // kind 1 -> -4 (mode 0xA, the briefing; seen in the running game for Circle,
            // ledger LevelSelect_EntryKind), kind 3 -> -8 (mode 0x12, the Time Attack
            // briefing); both load bns.021800 (seen in PCSX-Redux, in-game tests round 14)
            if (r == 0) {
                return -3;
            }

            if (r == 2) {
                return -6;
            }

            if (r == 3) {
                return -8;
            }

            return -4;
        case 0x2000:
            if (D_801398F4_eraStages[D_80139BA4_selEra].pairs[0].unk0 > D_80139BAC_selStage + 1 && LevelSelect_IsUnlocked_801382B4(D_80139BA4_selEra, D_80139BAC_selStage + 1) != 0) {
                D_80139BC0_statusBlinkTimer = 0;
                D_80139BAC_selStage++;
                Sound_PlaySE_800878D0(0);
                break;
            }

            if (D_80139BA4_selEra < 9 && LevelSelect_IsUnlocked_801382B4(D_80139BA4_selEra + 1, 0) != 0) {
                D_80139BB8_slidePhase = -1;
                D_80139BB4_slideX = 0;
                D_80139BC0_statusBlinkTimer = 0;
                Sound_PlaySE_800878D0(0xB);
            }
            break;
        case 0x8000:
            if (D_80139BAC_selStage > 0) {
                D_80139BAC_selStage--;
                D_80139BC0_statusBlinkTimer = 0;
                Sound_PlaySE_800878D0(0);
            } else if (D_80139BA4_selEra != 0) {
                D_80139BB4_slideX = 0;
                D_80139BB8_slidePhase = 1;
                D_80139BC0_statusBlinkTimer = 0;
                Sound_PlaySE_800878D0(0xB);
            }
            break;
        case 4:
            if (D_80139BA4_selEra != 0) {
                D_80139BB4_slideX = 0;
                D_80139BB8_slidePhase = 1;
                D_80139BC0_statusBlinkTimer = 0;
                Sound_PlaySE_800878D0(0xB);
            }
            break;
        case 8:
            if (D_80139BA4_selEra < 9 && LevelSelect_IsUnlocked_801382B4(D_80139BA4_selEra + 1, 0) != 0) {
                D_80139BB8_slidePhase = -1;
                D_80139BB4_slideX = 0;
                D_80139BC0_statusBlinkTimer = 0;
                Sound_PlaySE_800878D0(0xB);
            }
            break;
        case 0x100:
        case 0x1000:
        case 0x4000:
            break;
        }
        break;
    }

    return 0;
}

// D_80138A00_eraTable: 11 records of 0x15C bytes. From the data: char name[12]
// ("MESOZOIC", "CENOZOIC", ... "ETC"), then char rooms[24][12] (internal room
// names such as "JUNGLE1"), then s16 roomIds[24] at +0x12C, ended by -2.
// D_801398F4_eraStages: per era, byte 0 = number of levels, then {first room, room count}
// per level; pairs[k].firstRoom below is level k's first room.

// ---- Level status ---------------------------------------------------------

// Nonzero when level `level` of era `era` may be selected: its model is drawn
// full-bright (else dimmed), and Right / R1 only move onto unlocked levels.
s32 LevelSelect_IsUnlocked_801382B4(s32 era, s32 level) {
    s32 ret;
    s32 i;

    if (Room_Stage_80010CC0(D_80138A00_eraTable[era].roomIds[D_801398F4_eraStages[era].pairs[level].firstRoom]) == 1) {
        return 1;
    }

    // D_80139988_unlockStages[era][level] / D_801399B4_finalGetStages hold level ids for main's
    // Save_StageStatus_80096660 (clear status, CLEAR_STATUS_*): eras 0-8 need the listed level's
    // status > 0; eras 9 and 10 need status 2 for every level in finalGetStages
    if (era < 9) {
        return Save_StageStatus_80096660(D_80139988_unlockStages[level + (era * 4)]) > 0;
    }

    ret = 1;
    i = 0;
    while (D_801399B4_finalGetStages[i] > 0) {
        if (Save_StageStatus_80096660(D_801399B4_finalGetStages[i]) < 2) {
            ret = 0;
            break;
        }

        i++;
    }

    return ret;
}

// Per-level clear status: main's Save_StageStatus_80096660 on the Room_Stage of the level's
// first room (CLEAR_STATUS_*, include/game.h: 1 cleared, 2 every monkey caught). LevelSelect_Main
// draws a badge above the level for 1 (texture v 0..0xF) and, blinking every 15 frames, for 2
// (v 0x10..0x1F); for the cursor level at 2 it also alternates two bottom-left sprites, one with
// the best time and rank icon. The badge is a steady 'Clear' for 1 and a blinking 'All Clear' for 2
// (seen in PCSX-Redux, in-game tests round 14).
// Declared void, but Save_StageStatus's v0 passes through and LevelSelect_Main reads it.
void LevelSelect_ClearStatus_801383C8(s32 era, s32 level) {
    ((void (*)(s32))Save_StageStatus_80096660)(Room_Stage_80010CC0(D_80138A00_eraTable[era].roomIds[D_801398F4_eraStages[era].pairs[level].firstRoom]));
}

// Nonzero when the level's second badge is drawn: the yellow coin face (seen in the
// running game). Save_StageCoins_80098090(id) is compared with the coin total
// Stage_GetInfo_80097DEC wrote to the scratchpad, so it means every coin collected.
// Room_Stage_80010CC0 gives the level number of the level's first room; 7 and 14
// ("Buzz Attack Part 1/2" in the level names) test race flag bit 0x10 instead,
// and 30 never shows it.
s32 LevelSelect_AllCoins_80138444(s32 era, s32 level) {
    s32 id;

    id = Room_Stage_80010CC0(D_80138A00_eraTable[era].roomIds[D_801398F4_eraStages[era].pairs[level].firstRoom]);
    Stage_GetInfo_80097DEC(id, (AllCoinsPad *)0x1F800000);

    switch (id) {
    case 7:
        return Save_RaceFlags_80096590(0x13) & 0x10;
    case 14:
        return Save_RaceFlags_80096590(0x24) & 0x10;
    case 30:
        return 0;
    default:
        return Save_StageCoins_80098090(id) == (s16)((AllCoinsPad *)0x1F800000)->coinTotal;
    }
}

// ---- Camera, text and dots ------------------------------------------------

// Points the view matrix D_800E7980_viewMatrix from `a` towards `b`: yaw from the XZ
// direction, then pitch, with the translation set to -a and rotated into view
// space. Finally combined with D_800AF180_aspectMatrix (unknown).
void LevelSelect_LookAt_8013853C(SVECTOR *a, SVECTOR *b) {
    VECTOR dir;
    VECTOR nrm;
    s32 x1;
    s32 z1;
    s32 y;
    s32 len;

    D_800E7980_viewMatrix.t[0] = -a->vx;
    D_800E7980_viewMatrix.t[1] = -a->vy;
    D_800E7980_viewMatrix.t[2] = -a->vz;

    dir.vx = b->vx - a->vx;
    dir.vy = 0;
    dir.vz = b->vz - a->vz;
    if (dir.vx == 0 && dir.vz == 0) {
        dir.vz = 0x1000;
    }

    VectorNormal(&dir, &nrm);
    x1 = -nrm.vx;
    z1 = nrm.vz;
    dir.vy = b->vy - a->vy;
    VectorNormal(&dir, &nrm);
    y = nrm.vy;
    len = SquareRoot0(nrm.vz * nrm.vz + nrm.vx * nrm.vx);

    D_800E7980_viewMatrix.m[0][0] = z1;
    D_800E7980_viewMatrix.m[0][1] = 0;
    D_800E7980_viewMatrix.m[0][2] = x1;
    D_800E7980_viewMatrix.m[1][1] = len;
    D_800E7980_viewMatrix.m[2][1] = y;
    D_800E7980_viewMatrix.m[1][0] = (x1 * y) >> 12;
    D_800E7980_viewMatrix.m[1][2] = (-(y * z1)) >> 12;
    D_800E7980_viewMatrix.m[2][0] = (-(len * x1)) >> 12;
    D_800E7980_viewMatrix.m[2][2] = (len * z1) >> 12;

    ApplyMatrixLV(&D_800E7980_viewMatrix, (VECTOR *)D_800E7980_viewMatrix.t, (VECTOR *)D_800E7980_viewMatrix.t);
    CompMatrix(&D_800AF180_aspectMatrix, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}

// Draws a NUL-terminated string at D_80139CD0_textCursor as 16x16 sprites from
// a font texture page: glyph c sits at u = (c & 15) * 16, v = c & 0xF0, and the
// pen advances by D_80139BD0_glyphWidths[c]. Strings in this module are stored
// as glyph indices, which read as ASCII after adding 0x31. Each glyph is
// nudged up by one pixel at random, giving a slight jitter.
void LevelSelect_DrawText_801386DC(u8 *text) {
    Packet *p = D_800EC414_gamePrim;
    u32 ch;

    while ((ch = *text) != 0) {
        u32 *ot;
        u32 random, mode;

        p->len = 5;
        mode = (D_80139CD0_textCursor.tpage & 0x9FF) | 0xE1000200;
        ((u8 *)&p->color)[3] = 0x67;
        random = (D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1);
        p->mode = mode;
        p->x = D_80139CD0_textCursor.x;
        p->y = D_80139CD0_textCursor.y - ((random >> 8) & 1);
        p->u = (ch & 15) << 4;
        p->v = ch & 0xF0;
        p->clut = D_80139CD0_textCursor.clut;
        p->w = 16;
        p->h = 16;
        ot = D_80139CD0_textCursor.ot;
        addPrim24(ot, p);
        p++;
        D_80139CD0_textCursor.x += D_80139BD0_glyphWidths[ch];
        text++;
    }

    D_800EC414_gamePrim = p;
}

// Returns the n-th string (0-based) of a list of NUL-terminated strings
// stored back to back, e.g. D_801399C8_stageNames / D_80139B08_eraTitles.
u8 *LevelSelect_NthString_801387D8(u8 *p, s32 n) {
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

// Pixel width of a glyph string, using the same width table as DrawText.
s32 LevelSelect_TextWidth_80138808(u8 *str) {
    s32 total;

    total = 0;

    if (*str != 0) {
        do {
            total += D_80139BD0_glyphWidths[*str];
            str += 1;
        } while (*str != 0);
    }

    return total;
}

// Draws 300 white 1x1 tiles at positions from a 9-bit LCG (x, y in 0..511,
// the same sequence every call), at ot[4095]. Nothing in this module calls it.
void LevelSelect_DrawDots_80138848(void) {
    s32 state = 0, i = 0;
    Dot *p = D_800EC410_game.prim;
    DrawDotsDrawBuf *buf = (DrawDotsDrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    Tag *ot = &buf->ot[4095];

    do {
        s32 x;

        state = (state * 87 + 1) & 511;
        x = state;
        state = (state * 87 + 1) & 511;
        p->color = 0xFFFFFF;
        p->len = 2;
        ((u8 *)&p->color)[3] = 0x68;
        p->x = x;
        p->y = state;
        addPrim24(ot, p);
        p++;
        i++;
    } while (i < 300);

    (*(Dot **)&D_800EC414_gamePrim) = p;
}

// Returns (x + (rsin(a) >> 16), y + (rcos(a) >> 16)) packed as a DVECTOR, a = 32 x the distance
// from (x, y) to (0xC0, 0x80). rsin/rcos stay within +-4096, so each offset is 0 or -1. Nothing in this module calls it.
s32 Unused_SinCosNudge_80138918(s32 x, s32 y) {
    SVECTOR d;
    DVECTOR out;
    s32 ang;

    d.vx = 0xC0 - x;
    d.vy = 0x80 - y;
    d.vz = 0;
    ang = SquareRoot0(VectorNormalSS(&d, &d)) << 5;
    out.vx = x + (rsin(ang) >> 16);
    out.vy = y + (rcos(ang) >> 16);
    return *(s32 *)&out;
}
