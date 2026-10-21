#include "ctx.h"
#include "inline_n.h"
#include "tag24.h"
#define addPrim24MM(ot, prim) ({ u32 *_o = (u32 *)(ot); u32 _t = getaddr24(_o); setaddr24m(_o, (u32)(prim) << 8); setaddr24m(prim, _t); })
#define addPrim24M(ot, prim) ({ u32 *_o = (u32 *)(ot); u32 _t = getaddr24(_o); setaddr24m(_o, (u32)(prim) << 8); setaddr24(prim, _t); })
#undef addPrim24
#define addPrim24(ot, prim) ({ u32 *_o = (u32 *)(ot); u32 _t = getaddr24(_o); setaddr24(_o, (u32)(prim) << 8); setaddr24(prim, _t); })

typedef struct { u32 w[4]; } Unk16;

typedef struct { u8 d[0x20]; } Model;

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

typedef struct { u8 unk0; u8 unk1; } StructPair;
typedef struct { StructPair pairs[4]; u8 pad; } StructA;
typedef struct { s16 pad[150]; s16 arr[24]; } StructB;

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

extern Unk16 D_801389B8;
extern TextState D_80139CD0_textCursor;
extern GameView D_800EC410_game;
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
extern u32 D_80139BC0_statusBlinkTimer;
extern GameHiView D_800F4410_gameHi;
extern PadInfo D_800E53E0_pad;
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800E7DC0_projVerts;
extern StructA D_801398F4_eraStages[];
extern s8 D_80139958_stageNameIndex[][4];
extern StructB D_80138A00_eraTable[];
extern u8 D_801399C8_stageNames[];
extern u16 D_800AE9D0_rand1;

extern void Mem_Init_8008C0FC(void);
extern void LevelSelect_ClearScreen_80136000(void);
extern void SetGeomScreen(s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Room_ApplyFog_80032418(void);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void VSync(s32);
extern void Vram_MoveList_80069148(void *);
extern Model *Mem_Smalloc_8008C17C(s32);
extern void RoomModel_Bind_80015C54(void *, void *);
extern void Model_BindRigid_80015D30(void *, void *);
extern void Sound_StopSEResetVolume_80086248(void);
extern void Player_Init_8003274C(void);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern void LevelSelect_LookAt_8013853C(SVECTOR *, SVECTOR *);
extern void Vram_AnimateTextures_80069258(void);
extern void RotMatrixZ(s32, MATRIX *);
extern void RotMatrixY(s32, MATRIX *);
extern void RotMatrixX(s32, MATRIX *);
extern void RoomModel_Project_8001610C(void *, MATRIX *, MATRIX *);
extern void Model_DrawFlags7_8001A434(u32 *, MATRIX *, void *);
extern void LevelSelect_DrawModel_801376F0(SVECTOR *, SVECTOR *, void *, s32);
extern s32 Math_StepToward_800463C4(s32, s32, s32);
extern void LevelSelect_DrawEnvMapModel_80137848(SVECTOR *, SVECTOR *, void *, s32);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern s32 LevelSelect_IsUnlocked_801382B4(s32, s32);
extern void LevelSelect_DrawStageModel_8013759C(SVECTOR *, SVECTOR *, void *, s32);
extern s32 LevelSelect_ClearStatus_801383C8(s32, s32);
extern s32 LevelSelect_AllCoins_80138444(s32, s32);
extern u8 *LevelSelect_NthString_801387D8(u8 *, s32);
extern s32 LevelSelect_TextWidth_80138808(u8 *);
extern void LevelSelect_DrawText_801386DC(u8 *);
extern s32 Room_Stage_80010CC0(s32);
extern void Stage_GetInfo_80097DEC(s32, void *);
extern void Hud_DrawTime_8005F9A8(s32, s32, s32);
extern s32 TimeAttack_RankTimes_80097F40(s32);
extern void Hud_DrawRankIcon_8005F6BC(s32, s32, s32, s32);
extern void SetDrawTPage(void *, s32, s32, s32);
extern s32 LevelSelect_Update_8013792C(void);
extern void DrawSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void Save_StoreStageCursor_80095F2C(void);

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
    Model *models;
    Model *mp;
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
    D_800EC410_game.buf[1].draw.isbg = 1;
    D_800EC410_game.buf[0].draw.isbg = 1;
    D_800EC410_game.bufIdx = 0;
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
    p = (PolyFT4 *)D_800EC410_game.prim;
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
        ot = (u32 *)&D_800EC410_game;
        ot = D_800EC410_game.buf[0].ot + i;
        Pad_Update_80013254(2);

        if (D_800F4410_gameHi.selAdvance != 0) {
            D_800F4410_gameHi.selAdvance = 0;
            D_800E53E0_pad.unk168 |= 0x2000;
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
            Model_DrawFlags7_8001A434(&D_800EC410_game.buf[D_800EC410_game.bufIdx].ot[0xFFF], &D_800E7DC0_projVerts, models);
            SetGeomScreen(0x520);
            sp38.vx = -0x2EE;
            sp38.vy = -0x1CC;
            sp38.vz = 0x1EA0;
            sp40.vx = 0;
            sp40.vy = ang;
            sp40.vz = 0;
            LevelSelect_DrawModel_801376F0(&sp38, &sp40, &models[8], 0x1000);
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
            LevelSelect_DrawModel_801376F0(&sp38, &sp40, &models[7], 0x1000);
            sp38.vx = -0x2EE;
            sp38.vy = -0x1CC;
            sp38.vz = 0x1EA0;
            sp40.vx = ang * 2;
            sp40.vy = ang * 3;
            sp40.vz = ang;
            LevelSelect_DrawEnvMapModel_80137848(&sp38, &sp40, &models[2], 0x1000);
            sp38.vx = 0x2EE;
            sp38.vy = -0x230;
            sp38.vz = 0x1EA0;
            sp40.vx = 0;
            sp40.vy = -ang;
            sp40.vz = 0;
            LevelSelect_DrawModel_801376F0(&sp38, &sp40, &models[5], 0x1000);
            sp38.vx = 0x2EE;
            sp38.vy = -0x168;
            sp38.vz = 0x1EA0;
            sp40.vx = 0;
            sp40.vy = -ang;
            sp40.vz = 0;
            LevelSelect_DrawModel_801376F0(&sp38, &sp40, &models[6], 0x1000);
            sp38.vx = 0x2EE;
            sp38.vy = -0x1CC;
            sp38.vz = 0x1EA0;
            sp40.vx = 0;
            sp40.vy = ang;
            sp40.vz = 0;
            LevelSelect_DrawModel_801376F0(&sp38, &sp40, &models[4], 0x1000);
            SetGeomScreen(0xA4);

            if (D_80139BAC_selStage == 0 && D_80139BA4_selEra != 0 && D_80139BA4_selEra != 9) {
                sp38.vx = -0x60C;
                sp38.vy = 0x320;
                sp38.vz = (rcos(D_800EC410_game.frame << 4) >> 4) + 0x800;
                sp40.vx = 0;
                sp40.vy = 0x800;
                sp40.vz = 0;
                LevelSelect_DrawModel_801376F0(&sp38, &sp40, &models[1], 0x1000);
            }

            if (D_80139BAC_selStage == D_801398F4_eraStages[D_80139BA4_selEra].pairs[0].unk0 - 1 && D_80139BA4_selEra < 10 && LevelSelect_IsUnlocked_801382B4(D_80139BA4_selEra + 1, 0)) {
                sp38.vx = 0x60C;
                sp38.vy = 0x320;
                sp38.vz = (rcos(D_800EC410_game.frame << 4) >> 4) + 0x800;
                sp40.vx = 0;
                sp40.vy = 0;
                sp40.vz = 0;
                LevelSelect_DrawModel_801376F0(&sp38, &sp40, &models[1], 0x1000);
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
                sp40.vy = -(u16)D_800EC410_game.frame * 8;
                sp40.vz = 0;
                LevelSelect_DrawStageModel_8013759C(&sp38, &sp40, &mp[i], LevelSelect_IsUnlocked_801382B4(D_80139BA4_selEra, i) ? 0x1000 : 0x200);
                k = LevelSelect_ClearStatus_801383C8(D_80139BA4_selEra, i);
                if (k == 1 || (k == 2 && ((D_800EC410_game.frame / 15) & 1))) {
                    p = (PolyFT4 *)D_800EC410_game.prim;
                    sp38.vz = 0;
                    sp38.vx = 0;
                    sp38.vy = -0x400;
                    ot2 = D_800EC410_game.buf[D_800EC410_game.bufIdx].ot;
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
                    addPrim24(ot2, p);
                    p++;
                    D_800EC410_game.prim = (u8 *)p;
                }

                if (LevelSelect_AllCoins_80138444(D_80139BA4_selEra, i)) {
                    p2 = (PolyFT4 *)D_800EC410_game.prim;
                    sp38.vz = 0;
                    sp38.vx = 0;
                    sp38.vy = -0x200;
                    ot3 = D_800EC410_game.buf[D_800EC410_game.bufIdx].ot;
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
                    addPrim24(ot3, p2);
                    p2++;
                    D_800EC410_game.prim = (u8 *)p2;
                }
            }

            i = D_80139958_stageNameIndex[D_80139BA4_selEra][D_80139BAC_selStage];
            if (i != -1) {
                s = LevelSelect_NthString_801387D8(D_801399C8_stageNames, i);
                w = LevelSelect_TextWidth_80138808(s);
                D_80139CD0_textCursor.x = 0xC0 - w / 2;
                D_80139CD0_textCursor.y = 0x40;
                D_80139CD0_textCursor.clut = 0x3F63;
                D_80139CD0_textCursor.ot = D_800EC410_game.buf[D_800EC410_game.bufIdx].ot;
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

            spA = (Sprt *)D_800EC410_game.prim;
            spA->mode = 0xE1000207;
            spA->len = 5;
            spA->code = 0x65;
            spA->x = 0xCA;
            spA->y = 0xB4;
            spA->u = 0x80;
            spA->v = ((D_800EC410_game.frame >> 2) % 3 << 6) + 0x40;
            spA->w = 0x80;
            spA->h = 0x40;
            spA->clut = 0x7F27;
            addPrim24MM(D_800EC410_game.ot, spA);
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
            addPrim24MM(D_800EC410_game.ot, spA);
            spA++;
            D_800EC410_game.prim = (u8 *)spA;
            res = Room_Stage_80010CC0(D_80138A00_eraTable[D_80139BA4_selEra].arr[D_801398F4_eraStages[D_80139BA4_selEra].pairs[D_80139BAC_selStage].unk1]);
            Stage_GetInfo_80097DEC(res, (void *)0x1F800000);
            D_800F4410_gameHi.bestTime = *(s32 *)0x1F800000;

            if (LevelSelect_ClearStatus_801383C8(D_80139BA4_selEra, D_80139BAC_selStage) == 2 && res != 0x1E) {
                if ((D_80139BC0_statusBlinkTimer++ >> 6) & 1) {
                    Sprt *sp;
                    sp = (Sprt *)D_800EC410_game.prim;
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
                    addPrim24M(D_800EC410_game.ot, sp);
                    sp++;
                    D_800EC410_game.prim = (u8 *)sp;
                } else {
                    Sprt *sp;
                    sp = (Sprt *)D_800EC410_game.prim;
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
                    addPrim24M(D_800EC410_game.ot, sp);
                    sp++;
                    D_800EC410_game.prim = (u8 *)sp;
                    Hud_DrawTime_8005F9A8(0x2C, 0xD4, D_800F4410_gameHi.bestTime);
                    Hud_DrawRankIcon_8005F6BC(0x18, 0xC4, D_800F4410_gameHi.bestTime, TimeAttack_RankTimes_80097F40(res));
                }
            }

            ot = &D_800EC410_game.buf[D_800EC410_game.bufIdx].ot[1];
            l = (LineG2 *)D_800EC410_game.prim;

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
                addPrim24(ot, l);
                l++;
                *(u32 *)&l->r0 = r;
                l->rgb1 = 0;
                l->len = 4;
                l->code = 0x52;
                l->x0 = 0xC1;
                l->y0 = j;
                l->x1 = 0x180;
                l->y1 = j;
                addPrim24(ot, l);
                l++;
            }

            SetDrawTPage(l, 0, 1, 0);
            addPrim24(ot, l);
            D_800EC410_game.prim = (u8 *)l + 8;
        }

        ret = LevelSelect_Update_8013792C();
        if (ret < 0) {
            break;
        }

        DrawSync(0);
        VSync(2);
        D_800EC410_game.frame++;
        PutDispEnv(D_800EC410_game.buf[D_800EC410_game.bufIdx].disp);
        PutDrawEnv(&D_800EC410_game.buf[D_800EC410_game.bufIdx].draw);
        DrawOTag(&D_800EC410_game.buf[D_800EC410_game.bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
    }

    {
        u8 *str = LevelSelect_NthString_801387D8(D_801399C8_stageNames, D_80139958_stageNameIndex[D_80139BA4_selEra][D_80139BAC_selStage]);
        s32 c;
        for (c = 0; c < 0x10; c++) {
            D_800EC410_game.stageName[c] = str[c];
        }
    }

    DrawSync(0);
    VSync(0);

    switch (ret) {
    case -2:
        D_800EC410_game.gameMode = 0xB;
        break;
    case -1:
        D_800EC410_game.gameMode = 0;
        break;
    case -3:
        D_800EC410_game.gameMode = 8;
        break;
    case -4:
        D_800EC410_game.gameMode = 0xA;
        break;
    case -8:
        D_800EC410_game.gameMode = 0x12;
        break;
    case -6:
        D_800EC410_game.gameMode = 0x10;
        break;
    case -7:
        D_800EC410_game.gameMode = 0xD;
        break;
    }

    Save_StoreStageCursor_80095F2C();
    return 0;
}
