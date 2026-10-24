// results.c: the results screens after a stage (modes 0xC/0x14/0x19), 0x80136000-0x801394C0,
// Results_LookAt_80136000 .. Results_DrawRaceReward_801393F0 in address order (24 functions). One of the
// developers' original files, recovered from the link layout: it opens the module, at its load address; it runs to
// the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here,
// so only 5 of its function starts could begin an object unseen (16-aligned, no padding before them); none of them
// shows anything either way, so it is one file as far as the layout shows. The file name is ours: no string in the
// module names a source file. It builds in 3 parts (docs/build.md), because no single setting of this build
// reproduces the whole file: most of it with GCC 2.8.1 -O2 -G0 -mhard-float and gas; Results_Main_80136208: GCC
// 2.8.1 -O2 -G0 with maspsx; Results_CopyVramTile_80137D1C: GCC 2.8.1 -O2 -G0 -fno-schedule-insns with gas.
#include "ctx.h"
#include "scriptctl.h"
#include "roomgrid.h"
#include "game.h"
#include "pad.h"
#include "roommodel.h"
#include "tag24.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct {
    s16 unk0;
    u8 pad2[6];
    s16 unk8;
    u8 padA[6];
    s16 unk10;
} Unk801389F4;

typedef struct {
    u16 off;
    u16 x;
} Ent;

typedef struct {
    s32 n;
    Ent ent[1];
} Table;

typedef struct {
    u16 model;                          // index into Game.modelTable
    u16 rot;                            // placement rotation, stored in RoomModel.rotOrMtx
    u16 x;                              // placement x
    u16 y;                              // placement y
    u16 z;                              // placement z
    u16 unkA;
} Rec;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} UpdateTag;

typedef struct {
    u32 ot[0x1000];
    u8 pad[0x78];
} UpdateDrawBuf;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x, y;
    s16 w, h;
} Tile;

typedef struct {
    u8 pad0[0x18];
    void *animData;                     // animation data (after the anim table)
    u8 pad1C[0x5C - 0x1C];
    s16 animFrame;                      // current animation frame
    s16 anim;                           // current animation
    u8 pad60[0x10];
    s16 loopAnim;                       // animation started when the current one passes its end
    s16 flags;                          // bit 0 = active
    void *anims;                        // {start, end} per animation
    u8 pad78[0x88 - 0x78];
} Anim;

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} DrawTextPolyFT4;

typedef struct Entry {
    u16 start;                          // first frame of the animation
    u16 unk2;
} Entry;

typedef struct Obj {
    u8 pad0[0x5C];
    u16 animFrame;                      // current animation frame
    s16 anim;                           // current animation (index into anims)
    u8 pad60[0x70 - 0x60];
    u16 loopAnim;                       // animation started when the current one passes its end
    u16 flags;                          // bit 0 = active
    Entry *anims;                       // {start, end} per animation
    u16 dirToX;                         // facing lerp destination x
    u16 dirToY;                         // facing lerp destination y
    u16 dirToZ;                         // facing lerp destination z
    u16 dirSteps;                       // frames left in the facing lerp
    u16 posToX;                         // position lerp destination x
    u16 posToY;                         // position lerp destination y
    u16 posToZ;                         // position lerp destination z
    u16 posSteps;                       // frames left in the position lerp
} Obj;

typedef struct Event {
    u16 x;                              // text event x
    u16 y;                              // text event y
    u16 stringIdx;                      // index of the event's string (Results_NthString_801361D8(D_80139980_strings, n); read only by types 0, 1 and 4)
    s8 type;                            // draw kind: 0 Results_DrawText (scale 0x20), 1 Results_PrintAtCursor, 2 Results_DrawMonkeyIcons, 3 Results_DrawBanner, 4 Results_DrawText (scale 0x10), 5 Results_DrawTimeAttack / Results_DrawRaceReward
    s8 enabled;                         // 1 = drawn, 0 = skipped, negative ends the list
} Event;

typedef struct Sys {
    u8 pad0[0x128];
    u16 gameMode;                       // Game.gameMode seen through the +0x8000 alias
} Sys;

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    u8 tag[3], len;
    u32 mode;
} DrMode;

typedef struct Pair {
    u16 start;                          // first frame of the animation
    s16 end;                            // last frame of the animation
} Pair;

typedef struct Item {
    u8 pad0[0x14];
    s32 boneMats;                       // MATRIX * per bone
    u8 pad18[0xC];
    s32 posX;                           // position x
    s32 posY;                           // position y
    s32 posZ;                           // position z
    u8 pad30[0x2C];
    u16 animFrame;                      // current animation frame
    u16 anim;                           // current animation (index into anims)
    s16 dirX;                           // facing direction x
    s16 dirY;                           // facing direction y
    s16 dirZ;                           // facing direction z
    u8 pad66[0xA];
    s16 loopAnim;                       // animation started when the current one passes its end
    u16 flags;                          // bit 0 = active (updated and drawn)
    Pair *anims;                        // {start, end} per animation
    s16 dirToX;                         // facing lerp destination x
    s16 dirToY;                         // facing lerp destination y
    s16 dirToZ;                         // facing lerp destination z
    s16 dirSteps;                       // frames left in the facing lerp
    s16 posToX;                         // position lerp destination x
    s16 posToY;                         // position lerp destination y
    s16 posToZ;                         // position lerp destination z
    s16 posSteps;                       // frames left in the position lerp
} Item;

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
} Sprt8;

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    s16 x, y;
    u16 uv;
    u16 clut;
    s16 w, h;
} TpSprt;

typedef struct {
    s16 x;
    s16 y;
    s32 z;
} Unk80139E78;

typedef struct Cell {
    s32 xy;                             // packed screen x/y word (MESH_POINT.xy in Results_DrawSwirl_80138E74; unused here)
    union {
        u32 w;
        u8 b[4];
    } col;
} Cell;

typedef struct {
    unsigned int addr : 24;
    unsigned char len;
} P_TAG;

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

typedef struct UnkE7 {
    u8 unk0[0xA];
    u16 unkA;
} UnkE7;

typedef struct UnkF4 {
    UnkE7 *model;                       // model header (RigidModelHdr *); same 0x10-byte entry layout as GadgetModel
    s32 unk4;
    s32 unk8;
    s32 unkC;
} UnkF4;

typedef struct UnkArg {
    s32 unk0;
    s16 x;                              // draw position x
    s16 y;                              // draw position y
    s16 z;                              // draw position z
    u8 unkA[0xB];
    u8 rotY;                            // Y rotation (angle >> 6; << 6 into Matrix_RotateY_80014770)
} UnkArg;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 x;                              // draw position x
    s16 y;                              // draw position y
    s16 z;                              // draw position z
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s8  unk14;
    s8  rotY;                           // Y rotation (angle >> 6; << 6 into Matrix_RotateY_80014770)
    s16 unk16;
} Unk80139304;

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180_aspectMatrix;
extern Unk8 D_801394C0_clearRect;
extern Game D_800EC410_game;
extern ScriptCtl D_80139B70_scriptCtl;
extern s16 D_80139B74_scriptCtlClut;
extern u8 D_801395D4_loadListRace[];
extern u8 D_801395B4_loadListAllCleared[];
extern u8 D_80139594_loadList[];
extern s16 D_80139590_state;
extern s16 D_80139592_allCleared;
extern s16 D_80139A00_loading;
extern s16 D_80139A02_waitTimer;
extern RoomModel *D_800B4E24_roomModels;
extern Obj D_80139BD0_models[];
extern s16 D_80139894_scriptRaceWin[];
extern s16 D_8013990C_scriptRaceLose[];
extern Pad D_800E53E0_pad;
extern s16 D_80139848_scriptAllStagesCleared[];
extern s16 D_801395EC_scriptClear[];
extern s16 D_80139678_scriptAllClear[];
extern s16 D_801397C4_scriptTimeAttack[];
extern DrawTextPolyFT4 *D_800EC414_gamePrim;
extern u8 D_80139A04_glyphWidths[];
extern Event D_801399B0_textEvents[];
extern u8 D_80139980_strings[];
extern Sys D_800F4410_gameHi;
extern u8 D_800E7DC0_projVerts[];
extern s32 D_80139B04;
extern u8 D_80139B08_timeAttackText[];
extern s32 D_80139BBC_voiceTrack;
extern s32 D_80139B50_jitterTimer;
extern u16 D_800AE9D0_rand1;
extern s8 D_80139B54_allClearStages[];
extern Unk80139E78 *D_80139E78_swirlMesh;
extern UnkF4 D_800F4CF0_itemModels[];
extern void *D_800EC418_gameOt;

extern void VectorNormal(VECTOR *, VECTOR *);
extern s32 SquareRoot0(s32);
extern void ApplyMatrixLV(MATRIX *, VECTOR *, VECTOR *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void ScaleMatrixL(MATRIX *, VECTOR *);
extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(s32);
extern void ClearImage(void *, s32, s32, s32);
extern void SetGeomScreen(s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Mem_Init_8008C0FC(void);
extern void DrawSync(s32);
extern void Load_StartList_80011194(void *);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void VSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void Cd_Manage_800125B8(void);
extern void Cd_StopXA_8001231C(void);
extern void Sound_StopAndUnload_800870A8(s32);
extern s32 Save_RaceFlags_80096590(s32);
extern s32 Save_CutsceneSeen_80096648(s32);
extern s32 Load_Poll_800116C0(void);
extern void Sound_StopSEResetVolume_80086248(void);
extern void Room_SetAreaBoxes_800433A0(s32);
extern RoomModel *Mem_Smalloc_8008C17C(s32);
extern void RoomModel_Bind_80015C54(RoomModel *, void *);
extern void Model_Bind_80015AE0(Anim *, void *);
extern s32 Save_StageStatus_80096660(s32);
extern void RoomModels_Draw_80016F54(void);
extern void Sound_PlaySE_800878D0(s32);
extern void Text_SetPos_8008DE90(short a, short b);
extern void Text_Print_8008DEA8(int a);
extern s32 Text_Width_8008DEFC(u8 *);
extern void SetDrawStp(u8 *, s32);
extern void SetDrawMove(void *, Rect *, s32, s32);
extern void VectorNormalSS(s16 *, void *);
extern void Matrix_FromDirXZ_80014824(void *, s32);
extern void Model_PoseBones_800157A0(Item *, s32);
extern void Model_ProjectVerts_80016A80(Item *);
extern void Model_Draw_80017CF4(void *, s32 *, Item *);
extern s16 *TimeAttack_RankTimes_80097F40(u16);
extern void Hud_DrawTime_8005F9A8(s32, s32, s32);
extern void Hud_DrawRankIcon_8005F6BC(s32, s32, s32, s16 *);
extern void Cd_PlayXA_80011F6C(s32);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern s32 Save_ProgressByte_8009648C(s32);
extern s32 Room_Stage_80010CC0(s32);
extern void Matrix_RotateY_80014770(s32, MATRIX *);
extern void Model_ProjectRigid_800161E0(UnkF4 *, MATRIX *, u8 *);
extern void Model_EnvMapUVsRigid_80016D80(UnkF4 *);
extern void Model_DrawEnvMap_8001CE74(void *, u8 *, UnkF4 *);

static inline void addpUpdate(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

static inline void addpDrawMonkeyIcons(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }

static inline u16 rnd(void) {
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    return D_800AE9D0_rand1 >> 8;
}

static inline void addpDrawScanlines(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }

s32 Results_Update_801368FC(void);
void Results_RunScript_801374C4(void);
void Results_AddDrawStp_80137CA4(void);
void Results_CopyVramTile_80137D1C(s32 tile);
void Results_DrawMonkeyIcons_80137DC0(void);
void Results_UpdateModels_80137F48(Item *arr);
void Results_DrawBanner_80138368(void);
void Results_DrawTimeAttack_8013849C(void);
void Results_PlayXA_80138660(void);
void Results_DrawScanlines_801386B8(void);
void Results_CheckAllCleared_80138AF0(void);
void Results_InitSwirlMesh_80138B60(void);
void Results_DrawSwirl_80138E74(void);
void Results_SelectVoiceAndRank_80138F8C(void);
void Results_DrawRaceReward_801393F0(void);

// ---- Helpers --------------------------------------------------------------

void Results_LookAt_80136000(SVECTOR *eye, SVECTOR *target) {
    VECTOR dir;
    VECTOR unit;
    MATRIX scaleMtx;
    VECTOR scale;
    s32 nx, nz, ny;
    s32 r;

    D_800E7980_viewMatrix.t[0] = -eye->vx;
    D_800E7980_viewMatrix.t[1] = -eye->vy;
    D_800E7980_viewMatrix.t[2] = -eye->vz;

    dir.vx = target->vx - eye->vx;
    dir.vy = 0;
    dir.vz = target->vz - eye->vz;
    if (dir.vx == 0 && dir.vz == 0) {
        dir.vz = 0x1000;
    }

    VectorNormal(&dir, &unit);
    nx = -unit.vx;
    nz = unit.vz;
    dir.vy = target->vy - eye->vy;
    VectorNormal(&dir, &unit);
    ny = unit.vy;
    r = SquareRoot0(unit.vz * unit.vz + unit.vx * unit.vx);

    D_800E7980_viewMatrix.m[0][0] = nz;
    D_800E7980_viewMatrix.m[0][1] = 0;
    D_800E7980_viewMatrix.m[0][2] = nx;
    D_800E7980_viewMatrix.m[1][0] = (nx * ny) >> 12;
    D_800E7980_viewMatrix.m[1][1] = r;
    D_800E7980_viewMatrix.m[1][2] = (-(ny * nz)) >> 12;
    D_800E7980_viewMatrix.m[2][0] = (-(r * nx)) >> 12;
    D_800E7980_viewMatrix.m[2][1] = ny;
    D_800E7980_viewMatrix.m[2][2] = (r * nz) >> 12;

    ApplyMatrixLV(&D_800E7980_viewMatrix, (VECTOR *)&D_800E7980_viewMatrix.t[0], (VECTOR *)&D_800E7980_viewMatrix.t[0]);
    CompMatrix(&D_800AF180_aspectMatrix, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);

    Matrix_Identity_8004639C(&scaleMtx);
    scale.vx = 0x2000;
    scale.vy = 0x2000;
    scale.vz = 0x2000;
    ScaleMatrixL(&scaleMtx, &scale);
    CompMatrix(&scaleMtx, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}

// n-th string (0-based) of a list of NUL-terminated strings stored back to back.
u8 *Results_NthString_801361D8(u8 *s, s32 n) {
    s32 i = 0;

    if (n > 0) {
        do {
            if (*s == 0) {
                i++;
            }

            s++;
        } while (i < n);
    }

    return s;
}

// ---- Main loop ------------------------------------------------------------

// Stage results (modes 0xC, 0x14, 0x19; module bns.01D800). Identified from
// its text ("Monkeys Captured", "Clear Time", "Best Time", "Your time ranked",
// "New Record.", "Spike wins." / "Buzz wins."). Seen in PCSX-Redux: leaving
// Raining Lake gave mode 0xC and "ALL CLEAR!" (docs/game-modes.md), with
// bns.030000 also loaded in the second slot (0x8013D000).
// Afterwards: when allCleared is set it sets room 0xFF and keeps the mode,
// so the results run again with the all-cleared load list; otherwise
// time-attack results (0x14) go to the level select (9) and the rest to the
// Time Station (0xD). After level 6 or 13, while bit 0 of race room 0x13 /
// 0x24's Save_RaceFlags is clear, it goes instead to the Buzz Attack race
// briefing (0x17); after levels 24-29 / 17 it starts cutscene 4 / 1 (mode
// 0x1A) unless Save_CutsceneSeen says that scene was seen.
s32 Results_Main_80136208(void) {
    Unk8 rect;
    s32 k;
    s32 j;

    rect = D_801394C0_clearRect;
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    SetGeomScreen(0x148);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060_roomGrid.fogScale = 0;
    D_800EC060_roomGrid.fogStart = 0x1000;
    D_800EC060_roomGrid.modelFarZ = 0x1000;
    Mem_Init_8008C0FC();
    DrawSync(0);
    D_80139B74_scriptCtlClut = 0x3FDF;

    switch (D_800EC410_game.room) {
    case 0x13:
    case 0x24:
        Load_StartList_80011194(D_801395D4_loadListRace);
        D_80139B74_scriptCtlClut = 0x1B;
        break;
    case 0xFF:
        Load_StartList_80011194(D_801395B4_loadListAllCleared);
        break;
    default:
        Load_StartList_80011194(D_80139594_loadList);
        break;
    }

    D_800EC410_game.bufIdx = 0;
    Results_SelectVoiceAndRank_80138F8C();
    D_80139590_state = 0;
    D_80139B70_scriptCtl.tpage = 0x26;
    D_80139B70_scriptCtl.scale = 0x20;
    D_80139B70_scriptCtl.eye.vz = -0x1000;
    D_80139B70_scriptCtl.eye.vx = 0;
    D_80139B70_scriptCtl.eye.vy = 0;
    D_80139B70_scriptCtl.target.vx = 0;
    D_80139B70_scriptCtl.target.vy = 0;
    D_80139B70_scriptCtl.target.vz = 0;
    D_80139B70_scriptCtl.counterFlags = 0;
    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    D_800EC410_game.db[1].draw.r0 = 0;
    D_800EC410_game.db[0].draw.r0 = 0;
    D_800EC410_game.db[1].draw.g0 = 0;
    D_800EC410_game.db[0].draw.g0 = 0;
    D_800EC410_game.db[1].draw.b0 = 0;
    D_800EC410_game.db[0].draw.b0 = 0;
    Results_InitSwirlMesh_80138B60();

    do {
        Pad_Update_80013254(0);
        D_800EC410_game.frame++;
        Gfx_SwapBuffers_8005DF78();
        D_80139B70_scriptCtl.ot = (u32 *)((u8 *)&D_800EC410_game + D_800EC410_game.bufIdx * sizeof(DrawBuffer) + 0x4080);

        if (Results_Update_801368FC() < 0) {
            break;
        }

        DrawSync(0);
        VSync(2);

        switch (D_80139590_state) {
        case 1:
            k = D_80139B70_scriptCtl.wipePhase;
            if (k == 0) {
                Results_AddDrawStp_80137CA4();
                PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_80139B70_scriptCtl.wipePhase = 1;
                D_80139B70_scriptCtl.wipeBuf = D_800EC410_game.bufIdx;
            } else if (k == 1) {
                D_800EC410_game.db[1].draw.isbg = 0;
                D_800EC410_game.db[0].draw.isbg = 0;
                PutDispEnv(&D_800EC410_game.db[D_80139B70_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_80139B70_scriptCtl.wipeBuf ^ 1)].draw);
            } else if (k == 2) {
                PutDispEnv(&D_800EC410_game.db[D_80139B70_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_80139B70_scriptCtl.wipeBuf ^ 1)].draw);
                D_800EC410_game.db[1].draw.isbg = 1;
                D_800EC410_game.db[0].draw.isbg = 1;
                D_80139590_state = k;
            }
            break;
        case 3:
            j = D_80139B70_scriptCtl.wipePhase;
            if (j == 0) {
                PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_800EC410_game.db[1].draw.isbg = 0;
                D_800EC410_game.db[0].draw.isbg = 0;
                D_80139B70_scriptCtl.wipePhase = 1;
                D_80139B70_scriptCtl.wipeBuf = D_800EC410_game.bufIdx;
            } else if (j == 1) {
                PutDispEnv(&D_800EC410_game.db[D_80139B70_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_80139B70_scriptCtl.wipeBuf ^ 1)].draw);
            } else if (j == 2) {
                PutDispEnv(&D_800EC410_game.db[D_80139B70_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_80139B70_scriptCtl.wipeBuf ^ 1)].draw);
                D_80139590_state = 4;
            }
            break;
        default:
            PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
            PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
            break;
        }

        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
    } while (D_80139590_state != 4);

    DrawSync(0);
    VSync(0);
    Cd_StopXA_8001231C();
    Sound_StopAndUnload_800870A8(1);

    if (D_80139592_allCleared != 0) {
        D_800EC410_game.room = 0xFF;
    } else if (D_800EC410_game.gameMode == 0x14) {
        D_800EC410_game.gameMode = 9;
    } else {
        D_800EC410_game.gameMode = 0xD;

        if (D_800EC410_game.room == 0xFF) {
            return 0;
        }

        switch (D_800EC410_game.stage) {
        case 6:
            if (Save_RaceFlags_80096590(0x13) & 1) {
                return 0;
            }

            D_800EC410_game.room = 0x13;
            D_800EC410_game.gameMode = 0x17;
            D_800EC410_game.selEra = 2;
            D_800EC410_game.selStage = 0;
            break;
        case 13:
            if (Save_RaceFlags_80096590(0x24) & 1) {
                return 0;
            }

            D_800EC410_game.room = 0x24;
            D_800EC410_game.gameMode = 0x17;
            D_800EC410_game.selEra = 5;
            D_800EC410_game.selStage = 0;
            break;
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
            if (Save_CutsceneSeen_80096648(4)) {
                return 0;
            }

            D_800EC410_game.gameMode = 0x1A;
            D_800EC410_game.cutscene = 4;
            break;
        case 17:
            if (Save_CutsceneSeen_80096648(1)) {
                return 0;
            }

            D_800EC410_game.gameMode = 0x1A;
            D_800EC410_game.cutscene = 1;
            break;
        }
    }

    return 0;
}

// Per-frame step: 0 wait for the load and set up models and script, 1 open wipe, 2 run the script until a button or its end, 3 close wipe.
s32 Results_Update_801368FC(void) {
    s16 i;
    Table *base;
    RoomModel **pp;
    Rec *e;
    RoomModel *o;
    Anim *t;
    s32 *q;
    PolyFT4 *p;
    UpdateDrawBuf *buf;
    s32 k;
    s32 x;
    s32 y;
    s32 unused[2];

    switch (D_80139590_state) {
    case 0:
        if (D_80139A00_loading != 0 && Load_Poll_800116C0() < 0) {
            Sound_StopSEResetVolume_80086248();
            D_80139A00_loading = 0;
        }

        D_80139A02_waitTimer += 2;
        if (D_80139A02_waitTimer < 0x79) {
            return 0;
        }

        if (D_80139A00_loading != 0) {
            return 0;
        }

        D_80139A02_waitTimer = 0;
        Room_SetAreaBoxes_800433A0(0);
        base = (Table *)0x80154000;
        pp = &D_800B4E24_roomModels;
        D_800EC410_game.modelTable = (Table *)((u8 *)base + base->ent[10].off * 4);
        D_800EC410_game.modelPlacements = (Rec *)((u8 *)base + base->ent[11].off * 4 + 4);
        D_800EC410_game.modelCount = *(s32 *)((u8 *)base + base->ent[11].off * 4);
        *pp = Mem_Smalloc_8008C17C(D_800EC410_game.modelCount << 5);

        for (i = 0; i < D_800EC410_game.modelCount; i++) {
            D_800B4E24_roomModels[i].posX = ((Rec *)D_800EC410_game.modelPlacements)[i].x;
            D_800B4E24_roomModels[i].posZ = ((Rec *)D_800EC410_game.modelPlacements)[i].z;
            D_800B4E24_roomModels[i].posY = ((Rec *)D_800EC410_game.modelPlacements)[i].y;
            D_800B4E24_roomModels[i].areaMask = 0;
            RoomModel_Bind_80015C54(&D_800B4E24_roomModels[i], (u8 *)D_800EC410_game.modelTable + ((u16 *)D_800EC410_game.modelTable)[((Rec *)D_800EC410_game.modelPlacements)[i].model * 2 + 2] * 4);
            D_800B4E24_roomModels[i].rotOrMtx = ((Rec *)D_800EC410_game.modelPlacements)[i].rot;
            o = &D_800B4E24_roomModels[i];
            *o->model &= 0xFFFF1FFF;
            o->areaMask = 0xFFFF;
        }

        for (i = 0; i < 2; i++) {
            t = &((Anim *)&D_80139BD0_models)[i];
            Model_Bind_80015AE0(t, (u8 *)base + ((u16 *)base)[i * 2 + 2] * 4);
            q = (s32 *)(((u16 *)base)[i * 2 + 12] * 4 + (u32)base);
            t->animData = (u8 *)q + *q * 4 + 4;
            t->anims = (u8 *)base + ((u16 *)base)[i * 2 + 12] * 4 + 4;
            t->animFrame = 0;
            t->anim = 0;
            t->loopAnim = 0;
            t->flags = 0;
        }

        if (D_800EC410_game.room == 0xFF) {
            D_80139B70_scriptCtl.pc = (u16 *)D_80139848_scriptAllStagesCleared;
            D_80139B70_scriptCtl.counterLimits = (u8 *)0x80154000 + ((Table *)0x80154000)->ent[12].off * 4;
        } else {
            switch (D_800EC410_game.gameMode) {
            case 0xC:
                if (Save_StageStatus_80096660(D_800EC410_game.stage) >= 2) {
                    D_80139B70_scriptCtl.pc = (u16 *)D_80139678_scriptAllClear;
                    Results_CheckAllCleared_80138AF0();
                } else {
                    D_80139B70_scriptCtl.pc = (u16 *)D_801395EC_scriptClear;
                    D_800EC410_game.selAdvance = 1;
                }
                break;
            case 0x14:
                D_80139B70_scriptCtl.pc = (u16 *)D_801397C4_scriptTimeAttack;
                break;
            case 0x19:
                if (D_800EC410_game.transitionReq.h == 8) {
                    D_80139B70_scriptCtl.pc = (u16 *)D_80139894_scriptRaceWin;
                } else {
                    D_80139B70_scriptCtl.pc = (u16 *)D_8013990C_scriptRaceLose;
                }
                break;
            }
        }

        D_80139B70_scriptCtl.counter = 0;
        Results_RunScript_801374C4();
        Results_LookAt_80136000(&D_80139B70_scriptCtl.eye, &D_80139B70_scriptCtl.target);
        RoomModels_Draw_80016F54();
        Results_UpdateModels_80137F48((Item *)((Anim *)&D_80139BD0_models));
        D_80139590_state = 1;
        D_80139B70_scriptCtl.wipePhase = 0;
        D_80139B70_scriptCtl.wipeStep = 0;
        Sound_PlaySE_800878D0(0xAC);
        return 0;
    case 1:
        {
        UpdateDrawBuf *buf;
        PolyFT4 *p;
        s32 x, y;
        buf = (UpdateDrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        p = (PolyFT4 *)D_800EC410_game.prim;

        if (D_80139B70_scriptCtl.wipeStep < 6) {
            x = D_80139B70_scriptCtl.wipeStep * 3 * 64 / 5;
            if (x > 0xC0) {
                x = 0xC0;
            }

            y = 2;
        } else {
            y = (D_80139B70_scriptCtl.wipeStep - 5) * 30;
            x = 0xC0;

            if (y > 0x80) {
                y = 0x80;
            }
        }

        p->len = 9;
        p->code = 0x2D;
        p->x0 = 0xC0;
        p->y0 = 0x80 - y;
        p->x1 = x + 0xC0;
        p->y1 = 0x80 - y;
        p->x2 = 0xC0;
        p->y2 = y + 0x80;
        p->x3 = x + 0xC0;
        p->y3 = y + 0x80;
        p->tpage = D_80139B70_scriptCtl.wipeBuf ? 0x193 : 0x183;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0xC0;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = 0xFF;
        p->u3 = 0xC0;
        p->v3 = 0xFF;
        addpUpdate(&buf->ot[0xFFF], p);
        p++;
        p->len = 9;
        p->code = 0x2D;
        p->x0 = 0xC0 - x;
        p->y0 = 0x80 - y;
        p->x1 = 0xC0;
        p->y1 = 0x80 - y;
        p->x2 = 0xC0 - x;
        p->y2 = y + 0x80;
        p->x3 = 0xC0;
        p->y3 = y + 0x80;
        p->tpage = D_80139B70_scriptCtl.wipeBuf ? 0x190 : 0x180;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0xC0;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = 0xFF;
        p->u3 = 0xC0;
        p->v3 = 0xFF;
        addpUpdate(&buf->ot[0xFFF], p);
        p++;
        D_800EC410_game.prim = (u8 *)p;

        if (++D_80139B70_scriptCtl.wipeStep >= 0xB) {
            D_80139B70_scriptCtl.wipePhase = 2;
        }

        return 0;
        }
    case 2:
        Results_RunScript_801374C4();
        Results_LookAt_80136000(&D_80139B70_scriptCtl.eye, &D_80139B70_scriptCtl.target);
        RoomModels_Draw_80016F54();
        Results_UpdateModels_80137F48((Item *)((Anim *)&D_80139BD0_models));

        if (D_800EC410_game.gameMode == 0x19) {
            Results_DrawSwirl_80138E74();
        } else {
            Results_DrawScanlines_801386B8();
        }

        if ((D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x860) || (s16)*D_80139B70_scriptCtl.pc == 0x3FC0) {
            Sound_PlaySE_800878D0(0xAD);
            D_80139590_state = 3;
            D_80139B70_scriptCtl.wipePhase = 0;
            D_80139B70_scriptCtl.wipeStep = 10;
        }

        return 0;
    case 3:
        {
        UpdateDrawBuf *buf;
        PolyFT4 *p;
        s32 x, y;
        buf = (UpdateDrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        p = (PolyFT4 *)D_800EC410_game.prim;

        if (D_80139B70_scriptCtl.wipeStep < 6) {
            x = D_80139B70_scriptCtl.wipeStep * 3 * 64 / 5;
            if (x > 0xC0) {
                x = 0xC0;
            }

            y = 2;
        } else {
            x = 0xC0;
            y = (D_80139B70_scriptCtl.wipeStep - 5) * 30;
            if (y > 0x80) {
                y = 0x80;
            }
        }

        p->len = 9;
        p->code = 0x2D;
        p->x0 = 0xC0 - x;
        p->y0 = 0x80 - y;
        p->x1 = 0xC0;
        p->y1 = 0x80 - y;
        p->x2 = 0xC0 - x;
        p->y2 = y + 0x80;
        p->x3 = 0xC0;
        p->y3 = y + 0x80;
        p->tpage = D_80139B70_scriptCtl.wipeBuf ? 0x190 : 0x180;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0xC0;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = 0xFF;
        p->u3 = 0xC0;
        p->v3 = 0xFF;
        addpUpdate(&buf->ot[0xFFF], p);
        p++;
        p->code = 0x2D;
        p->len = 9;
        p->x0 = 0xC0;
        p->y0 = 0x80 - y;
        p->x1 = x + 0xC0;
        p->y1 = 0x80 - y;
        p->x2 = 0xC0;
        p->y2 = y + 0x80;
        p->x3 = x + 0xC0;
        p->y3 = y + 0x80;
        p->tpage = D_80139B70_scriptCtl.wipeBuf ? 0x193 : 0x183;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0xC0;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = 0xFF;
        p->u3 = 0xC0;
        p->v3 = 0xFF;
        addpUpdate(&buf->ot[0xFFF], p);
        p++;
        *(u32 *)&((Tile *)p)->r0 = 0;
        ((Tile *)p)->len = 3;
        ((Tile *)p)->code = 0x60;
        ((Tile *)p)->x = 0;
        ((Tile *)p)->y = 0;
        ((Tile *)p)->w = 0x180;
        ((Tile *)p)->h = 0x80 - y;
        addpUpdate(&buf->ot[0xFFF], p);
        p++;
        *(u32 *)&((Tile *)p)->r0 = 0;
        ((Tile *)p)->len = 3;
        ((Tile *)p)->code = 0x60;
        ((Tile *)p)->x = 0;
        ((Tile *)p)->y = y + 0x80;
        ((Tile *)p)->w = 0x180;
        ((Tile *)p)->h = 0x80 - y;
        addpUpdate(&buf->ot[0xFFF], p);
        p++;
        *(u32 *)&((Tile *)p)->r0 = 0;
        ((Tile *)p)->len = 3;
        ((Tile *)p)->code = 0x60;
        ((Tile *)p)->x = 0;
        ((Tile *)p)->y = 0;
        ((Tile *)p)->w = 0xC0 - x;
        ((Tile *)p)->h = 0x100;
        addpUpdate(&buf->ot[0xFFF], p);
        p++;
        *(u32 *)&((Tile *)p)->r0 = 0;
        ((Tile *)p)->len = 3;
        ((Tile *)p)->code = 0x60;
        ((Tile *)p)->x = x + 0xC0;
        ((Tile *)p)->y = 0;
        ((Tile *)p)->w = 0xC0 - x;
        ((Tile *)p)->h = 0x100;
        addpUpdate(&buf->ot[0xFFF], p);
        p++;
        D_800EC410_game.prim = (u8 *)p;

        if (--D_80139B70_scriptCtl.wipeStep < 0) {
            D_80139B70_scriptCtl.wipePhase = 2;
        }
        break;
        }
    }

    return 0;
}

// ---- Text -----------------------------------------------------------------

// Draws a glyph string as textured quads scaled to D_80139B70_scriptCtl.scale
// pixels per glyph (16 = normal size).
void Results_DrawText_801372CC(u8 *text) {
    DrawTextPolyFT4 *p = D_800EC414_gamePrim;
    s32 x = D_80139B70_scriptCtl.x, y = D_80139B70_scriptCtl.y;
    s32 scale = D_80139B70_scriptCtl.scale;
    u32 ch;

    for (; (ch = *text) != 0; text++) {
        u32 *ot;
        s32 u, v;

        p->x1 = x + scale - 1;
        p->x3 = x + scale - 1;
        u = (ch & 0xF) << 4;
        v = ch & 0xF0;
        p->u0 = u;
        p->u2 = u;
        p->v0 = v;
        p->v1 = v;
        p->len = 9;
        p->code = 0x2F;
        p->x0 = x;
        p->x2 = x;
        p->y0 = y;
        p->y1 = y;
        p->y2 = y + scale - 1;
        p->y3 = y + scale - 1;
        p->u1 = u + 15;
        p->u3 = u + 15;
        p->v2 = v + 15;
        p->v3 = v + 15;
        p->clut = D_80139B70_scriptCtl.clut;
        p->tpage = D_80139B70_scriptCtl.tpage;
        addp(D_80139B70_scriptCtl.ot, p);
        p++;
        x += (D_80139A04_glyphWidths[ch] * scale) / 16;
    }

    D_80139B70_scriptCtl.x = x;
    D_800EC414_gamePrim = p;
}

void Results_PrintAtCursor_801373F4(int str) {
    Text_SetPos_8008DE90(D_80139B70_scriptCtl.x, D_80139B70_scriptCtl.y);
    Text_Print_8008DEA8(str);
}

s32 Results_CenterTextX_80137434(u8 *text) {
 s32 width = Text_Width_8008DEFC(text);
 u8 *last = 0;
 s32 next;
 while((next = *text)) {
  if(next == 13) last = text + 1;
  text++;
 }

 if(last) {
  next = Text_Width_8008DEFC(last);
  if(width < next) width = next;
 }

 return (384 - width) >> 1;
}

// ---- Script ---------------------------------------------------------------

// Runs the u16 results script until the 0x3FC0 end op or an op that waits (0x200 wait, 0x380 counter wait, 0x280 loop jump), steps the eye/target lerps, then draws every enabled text event.
void Results_RunScript_801374C4(void) {
    ScriptCtl *s;
    u16 *pc;
    u16 op;
    s16 n;
    s32 k;
    s32 d;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 i;
    s32 v;
    Event *e;

    s = &D_80139B70_scriptCtl;
    pc = s->pc;

    if (s->counterFlags & 1) {
        v = s->counter;
        if (v < 0xFFFF) {
            v++;
        }

        s->counter = v;
        s->counterFlags |= 2;
    }
    while ((s16)*pc != 0x3FC0) {
        op = *pc;
        switch (op & 0x3FC0) {
        case 0x40:
            n = op & 0x3F;
            switch (n) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                pc++;
                D_80139BD0_models[n].posToX = *pc++;
                D_80139BD0_models[n].posToY = *pc++;
                D_80139BD0_models[n].posToZ = *pc++;
                D_80139BD0_models[n].posSteps = *pc;
                break;
            case 17:
                pc++;
                D_80139B70_scriptCtl.eye.vx = *pc++;
                D_80139B70_scriptCtl.eye.vy = *pc++;
                D_80139B70_scriptCtl.eye.vz = *pc;
                break;
            case 16:
                pc++;
                D_80139B70_scriptCtl.target.vx = *pc++;
                D_80139B70_scriptCtl.target.vy = *pc++;
                D_80139B70_scriptCtl.target.vz = *pc;
                break;
            case 19:
                pc++;
                D_80139B70_scriptCtl.eyeToX = *pc++;
                D_80139B70_scriptCtl.eyeToY = *pc++;
                D_80139B70_scriptCtl.eyeToZ = *pc++;
                D_80139B70_scriptCtl.eyeSteps = *pc;
                break;
            case 18:
                pc++;
                D_80139B70_scriptCtl.targetToX = *pc++;
                D_80139B70_scriptCtl.targetToY = *pc++;
                D_80139B70_scriptCtl.targetToZ = *pc++;
                D_80139B70_scriptCtl.targetSteps = *pc;
                break;
            }
            break;
        case 0x80:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_80139BD0_models[n].dirToX = *pc++;
                D_80139BD0_models[n].dirToY = *pc++;
                D_80139BD0_models[n].dirToZ = *pc++;
                D_80139BD0_models[n].dirSteps = *pc;
            }
            break;
        case 0x0:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_80139BD0_models[n].flags = *pc;
            }
            break;
        case 0x140:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_80139BD0_models[n].loopAnim = *pc;
            }
            break;
        case 0x400:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                D_80139BD0_models[n].loopAnim = (u16)D_80139B70_scriptCtl.resultLoopAnim;
            }
            break;
        case 0x180:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                k = (s16)*pc;
                D_80139BD0_models[n].anim = k;
                D_80139BD0_models[n].animFrame = D_80139BD0_models[n].anims[k].start;
                D_80139BD0_models[n].loopAnim = k;
            }
            break;
        case 0x1C0:
            pc++;
            D_80139B70_scriptCtl.wait = (s16)*pc;
            break;
        case 0x200:
            if (D_80139B70_scriptCtl.wait != 0) {
                D_80139B70_scriptCtl.wait--;
                goto done;
            }
            break;
        case 0x380:
            if ((u32)D_80139B70_scriptCtl.counter < (s16)pc[1]) {
                goto done;
            }

            pc++;
            break;
        case 0xC0:
            pc++;
            D_801399B0_textEvents[(s16)*pc].enabled = 1;
            break;
        case 0x240:
            D_80139B70_scriptCtl.loopPc = pc + 1;
            break;
        case 0x280:
            pc = D_80139B70_scriptCtl.loopPc;
            goto done;
        case 0x2C0:
            pc++;
            Results_CopyVramTile_80137D1C((s16)*pc++);
            continue;
        case 0x3C0:
            pc++;
            Results_PlayXA_80138660();
            continue;
        case 0x300:
            D_80139B70_scriptCtl.counterFlags = 1;
            break;
        }

        pc++;
    }
done:
    D_80139B70_scriptCtl.pc = pc;
    d = D_80139B70_scriptCtl.eyeSteps;
    if (d > 0) {
        s32 dx, dy, dz;
        dx = (D_80139B70_scriptCtl.eyeToX - D_80139B70_scriptCtl.eye.vx) / d;
        dy = (D_80139B70_scriptCtl.eyeToY - D_80139B70_scriptCtl.eye.vy) / d;
        dz = (D_80139B70_scriptCtl.eyeToZ - D_80139B70_scriptCtl.eye.vz) / d;
        D_80139B70_scriptCtl.eyeSteps = --d;
        D_80139B70_scriptCtl.eye.vx += dx;
        D_80139B70_scriptCtl.eye.vy += dy;
        D_80139B70_scriptCtl.eye.vz += dz;
    }

    d = D_80139B70_scriptCtl.targetSteps;
    if (d > 0) {
        s32 dx, dy, dz;
        dx = (D_80139B70_scriptCtl.targetToX - D_80139B70_scriptCtl.target.vx) / d;
        dy = (D_80139B70_scriptCtl.targetToY - D_80139B70_scriptCtl.target.vy) / d;
        dz = (D_80139B70_scriptCtl.targetToZ - D_80139B70_scriptCtl.target.vz) / d;
        D_80139B70_scriptCtl.targetSteps = --d;
        D_80139B70_scriptCtl.target.vx += dx;
        D_80139B70_scriptCtl.target.vy += dy;
        D_80139B70_scriptCtl.target.vz += dz;
    }

    for (e = D_801399B0_textEvents; e->enabled >= 0; e++) {
        if ((u8)e->enabled == 0) {
            continue;
        }

        D_80139B70_scriptCtl.x = e->x;
        D_80139B70_scriptCtl.y = e->y;

        switch (e->type) {
        case 0:
            D_80139B70_scriptCtl.scale = 0x20;
            Results_DrawText_801372CC(Results_NthString_801361D8(D_80139980_strings, e->stringIdx));
            break;
        case 1:
            Results_PrintAtCursor_801373F4((int)(Results_NthString_801361D8(D_80139980_strings, e->stringIdx)));
            break;
        case 2:
            Results_DrawMonkeyIcons_80137DC0();
            break;
        case 3:
            Results_DrawBanner_80138368();
            break;
        case 4:
            D_80139B70_scriptCtl.scale = 0x10;
            Results_DrawText_801372CC(Results_NthString_801361D8(D_80139980_strings, e->stringIdx));
            break;
        case 5:
            if (D_800F4410_gameHi.gameMode == 0x19) {
                Results_DrawRaceReward_801393F0();
            } else {
                Results_DrawTimeAttack_8013849C();
            }
            break;
        }
    }
}

// ---- VRAM helpers ---------------------------------------------------------

void Results_AddDrawStp_80137CA4(void) {
    u8 *prim = D_800EC410_game.prim;
    DrawBuf *buf;
    Tag *ot;

    SetDrawStp(prim, 1);
    buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ot = &buf->ot[0xFFF];
    addPrim24(ot, prim);
    D_800EC410_game.prim = prim + 0xC;
}

void Results_CopyVramTile_80137D1C(s32 tile) {
    u8 *prim = D_800EC410_game.prim;
    DrawBuf *buf;
    Tag *ot;
    Rect r;

    r.w = 0x10;
    r.h = 0x40;
    r.x = 0x230;
    r.y = tile * 64 + 0x40;
    SetDrawMove(prim, &r, 0x230, 0);
    buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ot = &buf->ot[0xFFF];
    addPrim24(ot, prim);
    D_800EC410_game.prim = prim + 0x18;
}

// ---- Screen parts ---------------------------------------------------------

void Results_DrawMonkeyIcons_80137DC0(void) {
    s32 i;
    s32 n;
    Sprt *p = D_800EC410_game.prim;
    u32 *ot = (u32 *)((u8 *)&((OtBuf *)D_800EC410_game.db[0].ot)[D_800EC410_game.bufIdx] + 0x4000);

    n = D_800EC410_game.monkeysCaught;
    for (i = 0; i < n; i++) {
        s32 x, y;
        x = D_80139B70_scriptCtl.x + (i % 8) * 24;
        y = D_80139B70_scriptCtl.y;
        p->x = x;
        y += (i / 8) * 24;
        p->y = y;
        p->len = 4;
        p->code = 0x67;
        p->w = 0x20;
        p->h = 0x20;
        p->v = (D_800EC410_game.frame % 10 >= 6) ? 0x40 : 0x60;
        p->u = 0xA0;
        p->clut = 0x3A7F;
        addpDrawMonkeyIcons(ot, p);
        p++;
    }

    ((DrMode *)p)->len = 1;
    ((DrMode *)p)->mode = 0xE100024F;
    addpDrawMonkeyIcons(ot, p);
    p++;
    (*(Sprt **)&D_800EC414_gamePrim) = p;
}

void Results_UpdateModels_80137F48(Item *arr) {
    u8 m[8];
    s32 i;
    s32 dx, dy, dz;
    s32 n;
    s32 m1;
    Pair *tbl;
    Item *p;
    s32 bit;

    for (i = 0; i < 5; i++) {
        p = &arr[i];
        if (!(p->flags & 1)) {
            continue;
        }

        bit = 1 << i;
        if (D_80139B70_scriptCtl.unk48 & bit) {
            continue;
        }

        if ((m1 = p->dirSteps) > 0) {
            dx = (p->dirToX - p->dirX) / m1;
            dy = (p->dirToY - p->dirY) / m1;
            dz = (p->dirToZ - p->dirZ) / m1;
            p->dirSteps = --m1;
            p->dirX += dx;
            p->dirY += dy;
            p->dirZ += dz;
        }

        if ((n = p->posSteps) > 0) {
            p->posX += (p->posToX - p->posX) / n;
            p->posY += (p->posToY - p->posY) / n;
            p->posZ += (p->posToZ - p->posZ) / n;
            p->posSteps = --n;
        }

        VectorNormalSS(&p->dirX, m);
        Matrix_FromDirXZ_80014824(m, p->boneMats);
        p->animFrame++;
        tbl = p->anims;
        if (tbl[p->anim].end < p->animFrame) {
            p->animFrame = tbl[p->loopAnim].start;
            p->anim = p->loopAnim;
        }

        Model_PoseBones_800157A0(p, 1);
        Model_ProjectVerts_80016A80(p);
        Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, ((s32 *)&D_800E7DC0_projVerts), p);
    }
}

void Results_DrawFrame_80138254(s32 x, s32 y, s32 w, s32 h) {
    s32 i, j;
    s32 u, v;
    Sprt8 *p = D_800EC410_game.prim;
    u32 *ot = D_800EC410_game.ot;

    for (j = 0; j < h; j += 8) {
        for (i = 0; i < w; i += 8) {
            *(u32 *)&p->r = 0x606060;
            p->len = 3;
            p->code = 0x76;
            p->x = x + i;
            p->y = y + j;
            p->clut = 0x77AB;

            if (i == 0)
                u = 0x80;
            else if (i + 8 >= w)
                u = 0x90;
            else
                u = 0x88;
            p->u = u;

            if (j == 0)
                v = 0xA0;
            else if (j + 8 >= h)
                v = 0xB0;
            else
                v = 0xA8;
            p->v = v;
            addPrim24m(ot, p);
            p++;
        }
    }

    ((DrMode *)p)->len = 1;
    ((DrMode *)p)->mode = 0xE100025A;
    addPrim24m(ot, p);
    p = (Sprt8 *)((DrMode *)p + 1);
    (*(Sprt8 **)&D_800EC414_gamePrim) = p;
}

void Results_DrawBanner_80138368(void) {
    TpSprt *p = D_800EC410_game.prim;
    u32 *ot = D_800EC410_game.ot;
    u16 uv, clut;
    s32 mode;
    s32 r;

    if (D_80139B04 == 0) {
        D_80139B04 = 1;
    }

    mode = D_800EC410_game.gameMode;
    r = Save_StageStatus_80096660(D_800EC410_game.stage);
    p->len = 5;
    p->code = 0x67;
    p->x = 0x1E;
    p->y = 0x1E;
    p->w = 0x100;
    p->h = 0x20;
    p->mode = 0xE1000238;
    switch (mode) {
    case 0xC:
        if (r >= 2) {
            uv = 0x2000;
            clut = 0x3FA7;
        } else {
            uv = 0;
            clut = 0x3F67;
        }
        break;
    case 0x14:
        uv = 0x4000;
        clut = 0x3F27;
        break;
    }

    p->uv = uv;
    p->clut = clut;
    addp(ot, p);
    p++;
    (*(TpSprt **)&D_800EC414_gamePrim) = p;
    Results_DrawFrame_80138254(0x18, 0x16, 0x110, 0x30);
}

// Time-attack block of the results screen (seen in PCSX-Redux): "Clear Time"
// (D_800EC410_game+0x8148), "Best Time" (+0x814C), "New Record." when faster, and
// "Your time ranked" Gold / Silver / Bronze from TimeAttack_RankTimes.
void Results_DrawTimeAttack_8013849C(void) {
    s16 *ptr;
    s32 val;

    val = D_800EC410_game.stageClock;
    ptr = TimeAttack_RankTimes_80097F40(D_800EC410_game.stage);
    D_80139B70_scriptCtl.scale = 0x10;
    D_80139B70_scriptCtl.x = 0x20;
    D_80139B70_scriptCtl.y = 0x4A;
    Results_DrawText_801372CC(Results_NthString_801361D8(D_80139B08_timeAttackText, 0));
    Hud_DrawTime_8005F9A8(0x40, 0x5C, val);
    D_80139B70_scriptCtl.x = 0x20;
    D_80139B70_scriptCtl.y = 0x6E;
    Results_DrawText_801372CC(Results_NthString_801361D8(D_80139B08_timeAttackText, 1));
    Hud_DrawTime_8005F9A8(0x40, 0x80, D_800EC410_game.bestTime);

    if (val < (u32)D_800EC410_game.bestTime) {
        D_80139B70_scriptCtl.x = 0x40;
        D_80139B70_scriptCtl.y = 0xD0;
        Results_DrawText_801372CC(Results_NthString_801361D8(D_80139B08_timeAttackText, 6));
    }

    if (ptr[0] >= val) {
        D_80139B70_scriptCtl.x = 0x34;
        D_80139B70_scriptCtl.y = 0x94;
        Results_DrawText_801372CC(Results_NthString_801361D8(D_80139B08_timeAttackText, 2));
        D_80139B70_scriptCtl.x = 0x8C;
        D_80139B70_scriptCtl.y = 0xB4;

        if (ptr[2] >= val) {
            Results_DrawText_801372CC(Results_NthString_801361D8(D_80139B08_timeAttackText, 3));
        } else if (ptr[1] >= val) {
            Results_DrawText_801372CC(Results_NthString_801361D8(D_80139B08_timeAttackText, 4));
        } else {
            Results_DrawText_801372CC(Results_NthString_801361D8(D_80139B08_timeAttackText, 5));
        }

        Hud_DrawRankIcon_8005F6BC(0x7C, 0xAC, val, ptr);
    }
}

// ---- Voice and scanlines --------------------------------------------------

void Results_PlayXA_80138660(void) {
    s32 track;

    if (D_800EC410_game.room == 0xFF) {
        Cd_PlayXA_80011F6C(0x17);
        return;
    }

    track = D_80139BBC_voiceTrack;
    if (track != 0) {
        Cd_PlayXA_80011F6C(track);
    }
}

void Results_DrawScanlines_801386B8(void) {
    Rect r;
    u8 *p;
    u32 *ot;
    s32 yoff, c, i, j, d, y;
    s32 t, lim, off;
    s32 amp;

    p = D_800EC410_game.prim;
    yoff = (D_800EC410_game.bufIdx != 0) << 8;
    r.x = 0;
    r.y = yoff + 0xFE;
    r.w = 0x180;
    r.h = 1;
    ot = D_800EC410_game.ot;
    SetDrawMove(p, &r, 0, yoff + 0xFF);
    addpDrawScanlines(ot, p);
    p += 0x18;
    c = 0x104 - D_800EC410_game.frame % 300;

    for (i = 1; i < 0x100; i += 2) {
        d = c - i;
        if (d < 0) {
            d = -d;
        }

        if (d < 26) {
            *(u32 *)(p + 0xC) = 0x101010;
            *(u32 *)(p + 4) = 0x202020;
        } else {
            *(u32 *)(p + 4) = 0x101010;
            *(u32 *)(p + 0xC) = 0x202020;
        }

        p[3] = 4;
        p[7] = 0x52;
        *(s16 *)(p + 8) = 0;
        *(s16 *)(p + 0xA) = i;
        *(s16 *)(p + 0x10) = 0x180;
        *(s16 *)(p + 0x12) = i;
        addpDrawScanlines(ot, p);
        p += 0x78;
        p[3] = 1;
        *(u32 *)(p + 4) = 0xE1000240;
        addpDrawScanlines(ot, p);
        p += 0x30;
    }

    D_800EC410_game.prim = p;
    t = D_80139B50_jitterTimer;
    D_80139B50_jitterTimer = t - 1;

    if (t >= 11) {
        lim = 0;
        amp = 4;
    } else {
        lim = 10;
        amp = 4;

        if (t <= 0) {
            D_80139B50_jitterTimer = (u16)(rnd() % 200) + 20;
        }
    }

    y = (D_800EC410_game.bufIdx != 0) << 8;
    for (j = 0; j < 0x100; j += 2, y += 2) {
        if ((u16)(rnd() % 100) <= lim) {
            off = rnd() % amp + amp / 2;
            if (off < 0) {
                r.x = -off;
                r.y = (yoff + 0xFF);
                r.w = off + 0x180;
                r.h = 1;
                SetDrawMove(p, &r, 0, y);
                addpDrawScanlines(ot, p);
                p += 0x18;
                r.x = 0;
                r.y = y;
                r.w = 0x180;
                r.h = 1;
                SetDrawMove(p, &r, 0, (yoff + 0xFF));
                addpDrawScanlines(ot, p);
                p += 0x18;
            }

            if (off > 0) {
                r.x = 0;
                r.y = (yoff + 0xFF);
                r.w = 0x180 - off;
                r.h = 1;
                SetDrawMove(p, &r, off, y);
                addpDrawScanlines(ot, p);
                p += 0x18;
                r.x = 0;
                r.y = y;
                r.w = 0x180;
                r.h = 1;
                SetDrawMove(p, &r, 0, (yoff + 0xFF));
                addpDrawScanlines(ot, p);
                p += 0x18;
            }
        }
    }

    D_800EC410_game.prim = p;
}

// ---- All clear and the swirl ----------------------------------------------

void Results_CheckAllCleared_80138AF0(void) {
    s16 ok;
    s32 i;

    ok = 1;

    for (i = 0; D_80139B54_allClearStages[i] > 0; i++) {
        if (Save_StageStatus_80096660(D_80139B54_allClearStages[i]) < 2) {
            ok = 0;
            break;
        }
    }

    D_80139592_allCleared = ok;
}

void Results_InitSwirlMesh_80138B60(void) {
    Unk80139E78 *p;
    s32 i;
    s32 j;
    s32 base;
    s32 r;

    D_80139E78_swirlMesh = (Unk80139E78 *)Mem_Smalloc_8008C17C(0x600);
    p = D_80139E78_swirlMesh;
    base = 0;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 16; j++) {
            r = (i * i * 300) / 144;
            p->x = ((rcos(base + (j << 8)) * r) >> 12) + 0xC0;
            p->y = ((rsin(base + (j << 8)) * r) >> 12) + 0x78;
            p->z = 0;
            p++;
        }

        base += 0x80;
    }
}

void Results_UpdateSwirlColors_80138C78(void) {
    Cell *p;
    Cell *c;
    Cell *l;
    Cell *r;
    s32 i;
    s32 x;
    s32 v;

    i = 12;
    p = (*(Cell **)&D_80139E78_swirlMesh) + 0xB0;
    do {
        x = 0;
        do {
            r = (x == 15) ? p - 15 : p + 1;
            l = (x == 0) ? p + 15 : p - 1;
            p->col.b[0] = ((r - 16)->col.b[0] + (l - 16)->col.b[0] + ((p - 16)->col.b[0] * 2)) >> 2;
            p->col.b[1] = ((r - 16)->col.b[1] + (l - 16)->col.b[1] + ((p - 16)->col.b[1] * 2)) >> 2;
            p->col.b[2] = ((r - 16)->col.b[2] + (l - 16)->col.b[2] + ((p - 16)->col.b[2] * 2)) >> 2;
            p++;
            x++;
        } while (x < 16);

        i--;
        p -= 32;
    } while (i >= 2);

    p = (*(Cell **)&D_80139E78_swirlMesh);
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

void Results_DrawSwirl_80138E74(void) {
    MESH_POLY_G4 *poly;
    MESH_POINT *src;
    MESH_POINT *next;
    u32 *ot;
    s32 i;
    s32 j;

    poly = D_800EC410_game.prim;
    src = (*(MESH_POINT **)&D_80139E78_swirlMesh);
    ot = D_800EC410_game.ot + 0xFFF;
    Results_UpdateSwirlColors_80138C78();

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

            addPrim24(ot, poly);
            poly++;
            src++;
            j++;
        } while (j < 16);

        i++;
    } while (i < 11);

    (*(MESH_POLY_G4 **)&D_800EC414_gamePrim) = poly;
}

// ---- Rank, voice and race reward ------------------------------------------

// Sets the model-hide bits (ctl+0x48), the XA voice track (ctl+0x4C; D_80139BBC_voiceTrack in race mode 0x19) and the time-attack loop animation (ctl+0x50) for this results screen.
void Results_SelectVoiceAndRank_80138F8C(void) {
    s16 *p;
    s32 a3;
    s32 a1;

    D_80139B70_scriptCtl.unk48 = 0;
    D_80139B70_scriptCtl.xaTrack = 0;
    D_80139B70_scriptCtl.resultLoopAnim = 0;

    if (D_800EC410_game.gameMode == 0xC || D_800EC410_game.gameMode == 0x14) {
        if (Save_StageStatus_80096660(0x11) > 0) {
            if (Save_ProgressByte_8009648C(4) != 5) {
                D_80139B70_scriptCtl.unk48 |= 1;
            }
        }

        if (Save_StageStatus_80096660(0x11) > 0) {
            if (Save_ProgressByte_8009648C(5) != 5) {
                D_80139B70_scriptCtl.unk48 |= 2;
            }
        }
    }

    switch (D_800EC410_game.gameMode) {
    case 0xC:
        if (!(D_80139B70_scriptCtl.unk48 & 2)) {
            if (Save_StageStatus_80096660(D_800EC410_game.stage) >= 2) {
                D_80139B70_scriptCtl.xaTrack = 0x20;
            } else {
                D_80139B70_scriptCtl.xaTrack = 0x1F;
            }
        }
        break;
    case 0x14:
        p = ((s16 * (*)(s32))TimeAttack_RankTimes_80097F40)(Room_Stage_80010CC0(D_800EC410_game.room));
        a3 = 0;
        a1 = 0;

        if (p[0] < (u32)D_800EC410_game.stageClock) {
            D_80139B70_scriptCtl.resultLoopAnim = 4;

            if (!(D_80139B70_scriptCtl.unk48 & 2)) {
                D_80139B70_scriptCtl.xaTrack = 0x25;
            }
        } else {
            if (p[0] >= (u32)D_800EC410_game.bestTime) {
                a3 = 1;

                if (p[1] >= (u32)D_800EC410_game.bestTime) {
                    a3 = 2;

                    if (p[2] >= (u32)D_800EC410_game.bestTime) {
                        a3 = 3;
                    }
                }
            }

            if (p[0] >= (u32)D_800EC410_game.stageClock) {
                a1 = 1;

                if (p[1] >= (u32)D_800EC410_game.stageClock) {
                    a1 = 2;

                    if (p[2] >= (u32)D_800EC410_game.stageClock) {
                        a1 = 3;
                    }
                }
            }

            if (a3 >= a1) {
                if ((u32)D_800EC410_game.stageClock < D_800EC410_game.bestTime) {
                    if (!(D_80139B70_scriptCtl.unk48 & 2)) {
                        D_80139B70_scriptCtl.xaTrack = 0x24;
                    }

                    D_80139B70_scriptCtl.resultLoopAnim = 3;
                } else {
                    D_80139B70_scriptCtl.xaTrack = 0;
                    D_80139B70_scriptCtl.resultLoopAnim = 8;
                }
            } else {
                switch (a1) {
                case 1:
                    D_80139B70_scriptCtl.xaTrack = 0x21;
                    D_80139B70_scriptCtl.resultLoopAnim = 5;
                    break;
                case 2:
                    D_80139B70_scriptCtl.xaTrack = 0x22;
                    D_80139B70_scriptCtl.resultLoopAnim = 6;
                    break;
                case 3:
                    D_80139B70_scriptCtl.xaTrack = 0x23;
                    D_80139B70_scriptCtl.resultLoopAnim = 7;
                    break;
                }

                if (D_80139B70_scriptCtl.unk48 & 2) {
                    D_80139B70_scriptCtl.xaTrack = 0;
                }
            }
        }
        break;
    case 0x19:
        if (D_800EC410_game.transitionReq.h == 8) {
            D_80139BBC_voiceTrack = 0x2A;
        } else {
            D_80139BBC_voiceTrack = 0x29;
        }
        break;
    }
}

void Results_DrawEnvMapModel_80139304(s32 modelId, UnkArg *obj) {
    MATRIX mtx;
    UnkF4 *ptr;
    u8 *verts;

    Matrix_Identity_8004639C(&mtx);
    mtx.t[0] = obj->x;
    mtx.t[1] = obj->y;
    mtx.t[2] = obj->z;
    Matrix_RotateY_80014770(obj->rotY << 6, &mtx);
    CompMatrix((MATRIX *)((u8 *)&D_800E7980_viewMatrix), &mtx, &mtx);
    ptr = &D_800F4CF0_itemModels[modelId];
    if (ptr->model->unkA != 0) {
        verts = (u8 *)0x1F800080;
    } else {
        verts = D_800E7DC0_projVerts;
    }

    Model_ProjectRigid_800161E0(ptr, &mtx, verts);
    Model_EnvMapUVsRigid_80016D80(ptr);
    *(u8 *)0x1F8003F4 = 2;
    Model_DrawEnvMap_8001CE74(D_800EC418_gameOt, verts, ptr);
}

// Five copies of shared model 0xD spin in a row. In rooms 0x13 and 0x24 only once
// race flags 0x18 are both set; in any other room always.
void Results_DrawRaceReward_801393F0(void) {
    Unk80139304 obj;
    s32 i;

    switch (D_800EC410_game.room) {
    case 0x13:
        if ((Save_RaceFlags_80096590(0x13) & 0x18) != 0x18) {
            return;
        }
        break;
    case 0x24:
        if ((Save_RaceFlags_80096590(0x24) & 0x18) != 0x18) {
            return;
        }
        break;
    }

    for (i = 0; i < 5; i++) {
        obj.x = (i * 0x100) - 0x200;
        obj.y = 0;
        obj.z = 0x500;
        obj.rotY = D_800EC410_game.frame + i * 8;
        Results_DrawEnvMapModel_80139304(0xD, (UnkArg *)&obj);
    }
}
