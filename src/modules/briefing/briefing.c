// briefing.c: the briefing before a stage (modes 8/0xA/0x12/0x17), 0x80136000-0x8013AE30, Briefing_LookAt_80136000
// .. Briefing_DrawWireTunnel_8013AC58 in address order (34 functions). One of the developers' original files,
// recovered from the link layout: it opens the module, at its load address; it runs to the end of the module's
// code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 5 of its
// function starts could begin an object unseen (16-aligned, no padding before them); none of them shows anything
// either way, so it is one file as far as the layout shows. The file name is ours: no string in the module names a
// source file. It builds in 2 parts (docs/build.md), because no single setting of this build reproduces the whole
// file: most of it with GCC 2.8.1 -O2 -G0 -mhard-float and gas; Briefing_Screen_801375B4: GCC 2.8.1 -O2 -G0
// -mhard-float with maspsx.
#include "ctx.h"
#include "game.h"
#include "tag24.h"
#include "scriptctl.h"
#include "roomgrid.h"
#include "pad.h"
#include "roommodel.h"

#define TILE_HEAD(p) \
    (p)->b = 0; \
    (p)->g = 0; \
    (p)->r = 0; \
    (p)->len = 3; \
    (p)->code = 0x60

#define FMT(buf, N, M)                                  \
    do {                                                \
        s32 n_ = (N);                                   \
        s32 q_;                                         \
        s32 m_;                                         \
        q_ = n_ / 10;                                   \
        n_ = n_ % 10;                                   \
        buf[0] = q_ ? q_ + 0x6A : 0xFF;                 \
        buf[1] = n_ < 6 ? n_ + 0x6A : n_ + 0x74;        \
        m_ = (M);                                       \
        buf[2] = 0x8D;                                  \
        if (m_ >= 10) {                                 \
            q_ = m_ / 10;                               \
            m_ = m_ % 10;                               \
            buf[3] = q_ + 0x6A;                         \
            buf[4] = m_ < 6 ? m_ + 0x6A : m_ + 0x74;    \
            buf[5] = 0;                                 \
        } else {                                        \
            buf[3] = m_ < 6 ? m_ + 0x6A : m_ + 0x74;    \
            buf[4] = 0;                                 \
        }                                               \
    } while (0)

#define FMT2(buf, N, M)                                  \
    {                                                   \
        s32 n_ = (N);                                   \
        s32 q_;                                         \
        s32 m_;                                         \
        q_ = n_ / 10;                                   \
        n_ = n_ % 10;                                   \
        buf[0] = q_ ? q_ + 0x6A : 0xFF;                 \
        buf[1] = n_ < 6 ? n_ + 0x6A : n_ + 0x74;        \
        m_ = (M);                                       \
        buf[2] = 0x8D;                                  \
        if (m_ >= 10) {                                 \
            q_ = m_ / 10;                               \
            m_ = m_ % 10;                               \
            buf[3] = q_ + 0x6A;                         \
            buf[4] = m_ < 6 ? m_ + 0x6A : m_ + 0x74;    \
            buf[5] = 0;                                 \
        } else {                                        \
            buf[3] = m_ < 6 ? m_ + 0x6A : m_ + 0x74;    \
            buf[4] = 0;                                 \
        }                                               \
    }

#define ABS(x) ((x) < 0 ? -(x) : (x))

typedef struct {
    u32 ot[4096];
    u8 pad4000[0x78];
} DrawBackgroundImageDrawBuf;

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
    u32 code;
} Mode;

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
    u16 pad;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} Poly;

typedef struct {
    u32 addr:24, len:8;
} Tag;

typedef struct {
    Tag ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y, w, h;
} Tile;

typedef struct {
    u8 b[8];
} Buf8;

typedef struct {
    u8 pad0[8];
    u16 file1;                          // file id of load-list entry 1 (plus n, picked by Room_Kind: 0/2/4/6/8/0xA/0xC)
    u8 padA[6];
    u16 file2;                          // file id of load-list entry 2 (plus the same n)
} Unk8013AF04;

typedef struct {
    u32 addr:24;
    u32 len:8;
} AnimateFaceTextureTag;

typedef struct {
    AnimateFaceTextureTag ot[0x1000];
    u8 pad[0x78];
} AnimateFaceTextureDrawBuf;

typedef struct {
    s16 x, y, w, h;
} RECT16;

typedef struct {
    u8 tag[3], len;
    u32 rgbc;
    u32 xy;
    u32 wh;
} TileW;

typedef struct {
    u8 pad0[0x18];
    u8 isbg;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 pad1C[0x5C - 0x1C];
} DrawEnv;

typedef struct {
    DrawEnv draw;
    u8 disp[0x14];
    u32 ot[0x1001];
    u8 pad[4];
} ScreenDrawBuf;

typedef struct {
    s16 file0;                          // file id of load-list entry 0
    u8 pad2[0xE];
    s16 file2;                          // file id of load-list entry 2
} Unk8013AEE4;

typedef struct {
    s16 bronzeTime;                     // rank time [0] (Bronze)
    s16 silverTime;                     // rank time [1] (Silver)
    s16 goldTime;                       // rank time [2] (Gold)
    s16 ultraTime;                      // fourth time, the 'Ultra time'
} Range;

typedef struct {
    u8 pad0[4];
    s16 unk4;                           // text event 0's +4 field (Event.unk4 in Briefing_RunScript_801385B0); written here only, nothing in the briefing reads it
    u8 pad6[6];
    s16 unkC;                           // text event 1's +4 field (Event.unk4 in Briefing_RunScript_801385B0); written here only, nothing in the briefing reads it
    u8 padE[6];
    s16 unk14;                          // text event 2's +4 field (Event.unk4 in Briefing_RunScript_801385B0); written here only, nothing in the briefing reads it
    u8 pad16[8];
    s8 event3Type;                      // type of text event 3 (-1 = draw nothing)
} Cfg;

typedef struct Unk80154000 {
    u32 words[14];                      // the file's word table (low half = word offset of a section)
    u16 extraModelOfs;                  // low half of the file word table entry 14: word offset of the room model bound into D_800B4E24_roomModels[4]
} Unk80154000;

typedef struct {
    u8 unk00[0x34];
    u16 unk34;
} Struct80154000;

typedef struct Rec {
    u16 model;                          // index into Game.modelTable
    u16 rot;                            // placement rotation, stored in RoomModel.rotOrMtx
    u16 x;                              // placement x
    u16 y;                              // placement y
    u16 z;                              // placement z
    u16 padA;
} Rec;

typedef struct Item {
    u8 pad0[0x18];
    u32 *animData;                      // animation data (after the anim table)
    u8 pad1C[0x5C - 0x1C];
    s16 animFrame;                      // current animation frame
    s16 anim;                           // current animation
    s16 dirX;                           // facing direction
    s16 dirY;                           // facing direction y
    s16 dirZ;                           // facing direction z
    u8 pad66[0x70 - 0x66];
    s16 loopAnim;                       // animation started when the current one ends
    s16 flags;                          // bit 0 active, bit 1 half wireframe
    u32 *anims;                         // {start, end} per animation
    u8 pad78[0x88 - 0x78];
} Item;

typedef struct {
    u8 tag[3], len;
    u32 mode;
} DrMode;

typedef struct Entry {
    u16 start;                          // first frame of the animation
    u16 unk2;
} Entry;

typedef struct Obj {
    u8 pad0[0x5C];
    u16 animFrame;                      // current animation frame
    s16 anim;                           // current animation (index into anims)
    u8 pad60[0x70 - 0x60];
    u16 loopAnim;                       // animation started when the current one ends; -1 holds
    u16 flags;                          // bit 0 = active, bit 1 = half wireframe
    Entry *anims;                       // {start, end} per animation
    u16 dirToX;                         // facing lerp destination
    u16 dirToY;                         // facing lerp destination y
    u16 dirToZ;                         // facing lerp destination z
    u16 dirSteps;                       // frames left in the facing lerp
    u16 posToX;                         // position lerp destination
    u16 posToY;                         // position lerp destination y
    u16 posToZ;                         // position lerp destination z
    u16 posSteps;                       // frames left in the position lerp
} Obj;

typedef struct Event {
    u16 x;                              // text event x
    u16 y;                              // text event y
    u16 unk4;
    s8 type;                            // 0 = Briefing_DrawStageInfo, 2 = Briefing_DrawBanner (blinking), 1 = nothing
    s8 enabled;                         // 1 = drawn (script op 0xC0), 0 = skipped, negative ends the list
} Event;

typedef struct Sys {
    u8 pad0[0x12E];
    u16 room;                           // Game.room seen through the +0x8000 alias
} Sys;

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} TpSprt;

typedef struct {
    u8 pad0[4];
    s16 monkeysCaught;                  // monkeys caught in the level
    u8 pad6[2];
    s16 stageMonkeys;                   // monkeys in the level
    u8 padA[4];
    s16 coinTotal;                      // coins in the level (level table byte 3; Specter Land sums 0x18-0x1D)
    u8 buf[8];
} Scratch;

typedef struct {
    s16 message;                        // index into D_8013B4CC_messages; negative ends the list
    s16 x;                              // line x
    s16 y;                              // line y
} TriEntry;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 monkeysCaught;                  // monkeys caught in the level
    u16 monkeysToCatch;                 // monkeys required to clear (level table byte 2)
    u16 stageMonkeys;                   // monkeys in the level (Stage_MonkeyCount)
    u16 monkeysToCatchTimeAttack;       // Time Attack monkeys to catch (level table byte 4)
    u16 padC[2];
    u16 clearStatus;                    // CLEAR_STATUS_* of the level
    u16 pad12;
    u8 stage18[0x10];                   // second Stage_GetInfo_80097DEC record, filled for level 0x18 (first Specter Land level) on the CLEARED path
    u16 stage18Status;                  // clear status of level 0x18 (the +0x14 record's +0x10)
} DrawStageInfoScratch;

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    u32 xy;
    u16 uv;
    u16 clut;
    u32 wh;
} DrawBannerTpSprt;

typedef struct {
    u8 tag[3], len;
    u32 mode, color;
    s16 x, y;
    u8 u, v;
    u16 clut, w, h;
} Packet;

typedef struct Pair {
    u16 start;                          // first frame of the animation
    s16 end;                            // last frame of the animation
} Pair;

typedef struct Model {
    u8 pad0[6];
    u16 vertCount;                      // model header vertex count
} Model;

typedef struct UpdateModelsItem {
    Model *model;                       // model header
    u8 pad4[0x10];
    s32 boneMats;                       // MATRIX * per bone
    u8 pad18[0xC];
    s32 posX;                           // position
    s32 posY;                           // position y
    s32 posZ;                           // position z
    u8 pad30[0x2C];
    u16 animFrame;                      // current animation frame
    u16 anim;                           // current animation (index into anims)
    s16 dirX;                           // facing direction
    s16 dirY;                           // facing direction y
    s16 dirZ;                           // facing direction z
    u8 pad66[0xA];
    s16 loopAnim;                       // animation started when the current one passes its end; -1 holds the last frame
    u16 flags;                          // bit 0 = active (updated and drawn), bit 1 = drawn half solid / half wireframe
    Pair *anims;                        // {start, end} per animation
    s16 dirToX;                         // facing lerp destination
    s16 dirToY;                         // facing lerp destination y
    s16 dirToZ;                         // facing lerp destination z
    s16 dirSteps;                       // frames left in the facing lerp
    s16 posToX;                         // position lerp destination
    s16 posToY;                         // position lerp destination y
    s16 posToZ;                         // position lerp destination z
    s16 posSteps;                       // frames left in the position lerp
} UpdateModelsItem;

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct Vtx3 {
    u16 sx;                             // projected screen x
    u16 sy;                             // projected screen y
    u16 sz;                             // projected depth (low half of SZ)
    u16 unk6;
} Vtx3;

typedef struct {
    s16 x;
    s16 y;
    s32 rgb;                            // point colour (PolyG4 colour word)
} MeshPoint;

typedef struct Cell {
    s32 xy;                             // packed screen x/y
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

typedef struct {
    unsigned int addr : 24;
    unsigned char len;
    u8 r0, g0, b0, code;
    u32 xy0;
    u32 xy1;
} LINE_F2;

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180_aspectMatrix;
extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern s16 D_8013AF4C_boxWipe;
extern Buf8 D_8013AE30_clearRect;
extern s32 D_8013AEE0_state;
extern s32 D_8013BA20_scriptCtlExtraModel;
extern s8 D_8013B48C_stageNameIndex[];
extern u8 D_8013AF50_stageNames[];
extern u8 D_800F4518_stageName[];
extern ScriptCtl D_8013B9D8_scriptCtl;
extern u8 D_8013B2B0_introScriptDefault[];
extern u8 D_8013B2EC_introScriptKind2[];
extern u8 D_8013B328_introScriptKind4[];
extern u8 D_8013B364_introScriptKind5[];
extern u8 D_8013B3A0_introScriptKind7[];
extern u8 D_8013B3DC_introScriptKind10[];
extern u8 D_8013B450_introScriptPark[];
extern Unk8013AF04 D_8013AF04_introLoadList;
extern s32 D_8013BA34_scriptCtlCounter;
extern s16 D_8013B4B4_introLoading;
extern s16 D_8013B4B6_introWaitTimer;
extern Obj D_8013B730_models[];
extern Pad D_800E53E0_pad;
extern u8 D_8013B090_script[];
extern u8 D_8013B1D0_scriptRace[];
extern u8 D_8013B130_scriptNotCleared[];
extern Unk8013AEE4 D_8013AEE4_screenLoadList;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern s16 D_8013B4BC_loading;
extern s16 D_8013B4BE_waitTimer;
extern Event D_8013AF24_textEvents[];
extern RoomModel *D_800B4E24_roomModels;
extern u32 *D_8013BA08_scriptCtlCounterLimits;
extern s16 D_8013B4C8_blinkTimer;
extern s16 D_8013B4C6_blinkRow;
extern u16 D_8013B4C0_blinkX[];
extern Sys D_800F4410_gameHi;
extern u8 D_8013B4CC_messages[];
extern u8 D_8013B608_linesRaceRule[];
extern u8 D_8013B5D2_linesCatchSpecter[];
extern u8 D_8013B58A_linesRemaining[];
extern u8 D_8013B578_linesCapture[];
extern u8 D_8013B5AE_linesCaptureMore[];
extern u8 D_8013B59C_linesCleared[];
extern u8 D_8013B5C0_linesCompleted[];
extern s16 D_8013B82A_model1Flags;
extern u8 D_8013B61C_glyphWidths[];
extern s32 D_8013B71C_countUp;
extern s32 D_800EA120_vertWork;
extern s32 D_800E9D40_boneMat1;
extern s32 D_800E7DC0_projVerts;
extern s32 D_8013B720_jitterTimer;
extern MeshPoint *D_8013BA38_swirlMesh;

extern long VectorNormal(VECTOR *, VECTOR *);
extern long SquareRoot0(long);
extern void ApplyMatrixLV(MATRIX *, VECTOR *, VECTOR *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void ScaleMatrixL(MATRIX *, VECTOR *);
extern s32 Save_ProgressByte_8009648C(s32);
extern void ClearImage(void *, s32, s32, s32);
extern void DrawSync(s32);
extern s32 Room_Stage_80010CC0(s32);
extern void Stage_GetInfo_80097DEC(s32, void *);
extern void VSync(s32);
extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(s32);
extern void SetGeomScreen(s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Mem_Init_8008C0FC(void);
extern s32 Room_Kind_80010CA4(s32);
extern void Load_StartList_80011194(void *);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void Cd_Manage_800125B8(void);
extern void func_800965BC(u16);
extern void SetDrawMove(void *, Rect *, s32, s32);
extern s32 Load_Poll_800116C0(void);
extern void Sound_StopSEResetVolume_80086248(void);
extern void RoomModels_Draw_80016F54(void);
extern void Sound_PlaySE_800878D0(s32);
extern void Sound_StopAndUnload_800870A8(s32);
extern s32 Save_StageStatus_80096660(s32);
extern s32 TimeAttack_RankTimes_80097F40(s32);
extern void Player_SetEyeTexture_80067C68(s32);
extern void Load_StartTable_80011104(s32, s32);
extern void RoomModel_Bind_80015C54(void *arg0, u32 *arg1);
extern void Room_SetAreaBoxes_800433A0(s32);
extern RoomModel *Mem_Smalloc_8008C17C(s32);
extern void Model_Bind_80015AE0(Item *, u32 *);
extern void Cd_PlayXA_80011F6C(s32);
extern s32 Save_StageCoins_80098090(s32);
extern s32 Font_StringWidth_800822C4(s32);
extern void Hud_DrawTime_8005F9A8(s32, s32, s32);
extern void Hud_DrawRankIcon_8005F6BC(s32, s32, s32, s32);
extern void SetDrawStp(void *, s32);
extern s32 rsin(s32);
extern void Model_DrawWireframe_8001C938(void *, s32 *, UpdateModelsItem *);
extern void RoomModel_Project_8001610C(void *, s32 *, s32 *);
extern void RoomModel_Draw_80017F1C(void *, s32 *, void *, s32);
extern void VectorNormalSS(s16 *, void *);
extern void Matrix_FromDirXZ_80014824(void *, s32);
extern void Model_PoseBones_800157A0(UpdateModelsItem *, s32);
extern void Model_ProjectVerts_80016A80(UpdateModelsItem *);
extern void Model_Draw_80017CF4(void *, s32 *, UpdateModelsItem *);
extern s32 Text_Width_8008DEFC(u8 *);
extern int rcos(int);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);

static inline void addpDrawBackgroundImage(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

static inline void addpDrawIconRow(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }

static inline void addpDrawBoxWipe(Tag *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

static inline void addpIntroUpdate(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

static inline void addp(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

static inline u16 rnd(void) {
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    return D_800AE9D0_rand1 >> 8;
}

s32 Briefing_Intro_80136A1C(void);
s32 Briefing_IntroUpdate_80137198(void);
s32 Briefing_Screen_801375B4(void);
s32 Briefing_ScreenUpdate_80137C88(void);
void Briefing_BindExtraModel_801380DC(void);
void Briefing_SetCounterLimits_80138118(void);
s32 Briefing_LoadModels_80138138(s32 n);
void Briefing_RunScript_801385B0(void);
void Briefing_DrawStageInfo_80139248(void);
void Briefing_DrawBanner_80139508(void);
void Briefing_DrawText_80139660(u8 *text);
void Briefing_DrawBlackBackground_80139748(void);
void Briefing_DrawBigNumber_8013982C(s32 x, s32 y, s32 n);
void Briefing_UpdateModels_801399DC(UpdateModelsItem *arr);
void Briefing_CopySplitRow_80139E44(s32 row);
void Briefing_ClampVertsY_80139F18(s32 mode, s32 count, s32 limit);
void Briefing_DrawOpenWipe_80139FF0(s32 x, s32 y);
void Briefing_DrawCloseWipe_8013A144(s32 x, s32 y);
void Briefing_DrawScanlines_8013A3F4(void);
void Briefing_InitSwirlMesh_8013A82C(void);
void Briefing_DrawSwirl_8013AB40(void);

// ---- Helpers --------------------------------------------------------------

void Briefing_LookAt_80136000(SVECTOR *eye, SVECTOR *target)
{
    VECTOR dir;
    VECTOR out;
    MATRIX scaleMtx;
    VECTOR scale;
    long a, b, c, r;

    D_800E7980_viewMatrix.t[0] = -eye->vx;
    D_800E7980_viewMatrix.t[1] = -eye->vy;
    D_800E7980_viewMatrix.t[2] = -eye->vz;

    dir.vx = target->vx - eye->vx;
    dir.vy = 0;
    dir.vz = target->vz - eye->vz;
    if (dir.vx == 0 && dir.vz == 0) {
        dir.vz = 0x1000;
    }

    VectorNormal(&dir, &out);
    a = -out.vx;
    c = out.vz;
    dir.vy = target->vy - eye->vy;
    VectorNormal(&dir, &out);
    b = out.vy;
    r = SquareRoot0(out.vz * out.vz + out.vx * out.vx);

    D_800E7980_viewMatrix.m[0][0] = c;
    D_800E7980_viewMatrix.m[0][1] = 0;
    D_800E7980_viewMatrix.m[0][2] = a;
    D_800E7980_viewMatrix.m[1][0] = (a * b) >> 12;
    D_800E7980_viewMatrix.m[1][1] = r;
    D_800E7980_viewMatrix.m[1][2] = -(b * c) >> 12;
    D_800E7980_viewMatrix.m[2][0] = -(r * a) >> 12;
    D_800E7980_viewMatrix.m[2][1] = b;
    D_800E7980_viewMatrix.m[2][2] = (r * c) >> 12;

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
u8 *Briefing_NthString_801361D8(u8 *p, s32 n) {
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

// ---- Background, icons and wipe -------------------------------------------

s32 Briefing_DrawBackgroundImage_80136208(void) {
    Game *g = &D_800EC410_game;
    u8 *p = g->prim;
    u8 *q;

    *(u32 *)&((Sprt *)p)->r = 0x808080;
    ((Sprt *)p)->len = 4;
    ((Sprt *)p)->code = 0x64;
    ((Sprt *)p)->x = 0;
    ((Sprt *)p)->y = 0;
    ((Sprt *)p)->u = 0;
    ((Sprt *)p)->v = 0;
    ((Sprt *)p)->w = 0xFF;
    ((Sprt *)p)->h = 0xF0;
    ((Sprt *)p)->clut = 0x3C5C;
    { DrawBackgroundImageDrawBuf *bb = (DrawBackgroundImageDrawBuf *)g->db[0].ot; u32 *ot = &bb[g->bufIdx].ot[0xFFF]; addPrim24(ot, p); }
    q = p + sizeof(Sprt); p = 0;
    ((Mode *)q)->len = 1;
    ((Mode *)q)->code = 0xE1000307;
    { DrawBackgroundImageDrawBuf *bb = (DrawBackgroundImageDrawBuf *)g->db[0].ot; u32 *ot = &bb[g->bufIdx].ot[0xFFF]; addPrim24(ot, q); }
    p = q + sizeof(Mode); q = 0;
    *(u32 *)&((Sprt *)p)->r = 0x808080;
    ((Sprt *)p)->len = 4;
    ((Sprt *)p)->code = 0x64;
    ((Sprt *)p)->x = 0xFF;
    ((Sprt *)p)->y = 0;
    ((Sprt *)p)->u = 0;
    ((Sprt *)p)->v = 0;
    ((Sprt *)p)->w = 0x80;
    ((Sprt *)p)->h = 0xF0;
    ((Sprt *)p)->clut = 0x3C5C;
    { DrawBackgroundImageDrawBuf *bb = (DrawBackgroundImageDrawBuf *)g->db[0].ot; u32 *ot = &bb[g->bufIdx].ot[0xFFF]; addPrim24(ot, p); }
    q = p + sizeof(Sprt); p = 0;
    ((Mode *)q)->len = 1;
    ((Mode *)q)->code = 0xE100030B;
    { DrawBackgroundImageDrawBuf *bb = (DrawBackgroundImageDrawBuf *)g->db[0].ot; u32 *ot = &bb[g->bufIdx].ot[0xFFF]; addPrim24(ot, q); }
    p = q + sizeof(Mode); q = 0;
    g->prim = p;
    return 0;
}

// Unreferenced: draws n 24x24 icons 16 px apart, the first k with u 0x80 and the rest with u 0xA0; the texture row flips between v 0 and v 0x20 on a 16-frame cycle (frame & 0xF >= 9).
s32 Briefing_DrawIconRow_80136394(s32 x, s32 y, s32 n, s16 k) {
    s32 i;
    Poly *p;
    s32 y0;

    i = 0;
    p = D_800EC410_game.prim;
    n = (s16)n;
    y0 = y;

    if (i < n) {
        y += 0x18;
        do {
        s32 xx = x + i * 16;
        *(u32 *)&p->r = 0x808080;
        p->len = 9;
        p->code = 0x2C;
        p->x0 = xx;
        p->y0 = y0;
        p->x1 = xx + 0x18;
        p->y1 = y0;
        p->x2 = xx;
        p->y2 = y;
        p->x3 = xx + 0x18;
        p->y3 = y;

        if ((D_800EC410_game.frame & 0xF) >= 9) {
            p->u0 = (i < k) ? 0x80 : 0xA0;
            p->v0 = 0x20;
            p->u1 = (i < k) ? 0xA0 : 0xC0;
            p->v1 = 0x20;
            p->u2 = (i < k) ? 0x80 : 0xA0;
            p->v2 = 0x40;
            p->u3 = (i < k) ? 0xA0 : 0xC0;
            p->v3 = 0x40;
        } else {
            p->u0 = (i < k) ? 0x80 : 0xA0;
            p->v0 = 0;
            p->u1 = (i < k) ? 0xA0 : 0xC0;
            p->v1 = 0;
            p->u2 = (i < k) ? 0x80 : 0xA0;
            p->v2 = 0x20;
            p->u3 = (i < k) ? 0xA0 : 0xC0;
            p->v3 = 0x20;
        }

        p->clut = 0x18B4;
        p->tpage = 0xD;
        {
            DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
            Tag *ot = buf->ot;
            addpDrawIconRow(ot, p);
        }

        p++;
        } while (++i < n);
    }

    (*(Poly **)&D_800EC414_gamePrim) = p;
    return 0;
}

s32 Briefing_DrawBoxWipe_80136588(s16 d) {
    s32 dir = d;
    Tile *p = D_800EC410_game.prim;
    s32 off;
    s32 q;

    off = (dir < 0) ? 0x100 : 0;
    TILE_HEAD(p);
    p->x = 0;
    p->w = 0x180;
    p->y = off + (D_8013AF4C_boxWipe + 0x6A);
    p->h = 0x88 - D_8013AF4C_boxWipe;
    {
        DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        Tag *ot = buf->ot;
        addpDrawBoxWipe(ot, p);
    }

    p++;
    TILE_HEAD(p);
    p->x = 0;
    p->y = off;
    p->w = 0x180;
    p->h = 0x6A - D_8013AF4C_boxWipe;
    {
        DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        Tag *ot = buf->ot;
        addpDrawBoxWipe(ot, p);
    }

    p++;
    TILE_HEAD(p);
    p->x = 0;
    p->y = off;
    p->h = 0x100;
    p->w = 0xC0 - (D_8013AF4C_boxWipe * 384) / 152;
    {
        DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        Tag *ot = buf->ot;
        addpDrawBoxWipe(ot, p);
    }

    p++;
    TILE_HEAD(p);
    q = (D_8013AF4C_boxWipe * 384) / 152;
    p->y = off;
    p->h = 0x100;
    p->x = q + 0xC0;
    p->w = 0xC0 - q;
    {
        DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        Tag *ot = buf->ot;
        addpDrawBoxWipe(ot, p);
    }

    p++;
    D_800EC410_game.prim = p;

    switch (dir) {
    case 0:
        D_8013AF4C_boxWipe = 0;
        break;
    case 1:
        D_8013AF4C_boxWipe += 2;
        if (D_8013AF4C_boxWipe >= 0x4D) {
            D_8013AF4C_boxWipe = 0x4C;
            return 1;
        }
        break;
    case -1:
        D_8013AF4C_boxWipe -= 2;
        if (D_8013AF4C_boxWipe < 0) {
            D_8013AF4C_boxWipe = 0;
            return -1;
        }
        break;
    }

    return 0;
}

// ---- Main loop, intro and the briefing screen -----------------------------

// Stage briefing before a stage (modes 8, 0xA, 0x12, 0x17; module bns.021800).
// Seen in PCSX-Redux: 0xA "This stage has been COMPLETED" with monkeys and coin
// counts, 0x12 "TIME ATTACK! Capture N monkeys, Beat the best time", and mode 8
// after the NEW GAME intro (room 1). Mode 8 (first visit) first runs
// Briefing_Intro_80136A1C, then carries on as 0xA. Next mode: 0x12 -> 0x13 (time attack
// play), 0x17 -> 0x18 (Buzz Attack race), otherwise 0xB (normal play).
s32 Briefing_Main_8013683C(void) {
    Buf8 rect;
    s32 id;
    s8 c;
    u8 *src;
    u8 *dst;

    rect = D_8013AE30_clearRect;
    D_8013AEE0_state = 0;

    if (D_800EC410_game.gameMode == 8) {
        Briefing_Intro_80136A1C(); // first visit only: an extra screen before the briefing
        D_800EC410_game.gameMode = 0xA;
        D_8013AEE0_state = 0;
        D_8013BA20_scriptCtlExtraModel = 0;
    }

    if (D_800EC410_game.room == 6) {
        if (Save_ProgressByte_8009648C(0xB) != 5) {
            ClearImage(&rect, 0, 0, 0);
            DrawSync(0);
            D_800EC410_game.gameMode = 0x1A;
            D_800EC410_game.cutscene = 7;
            return 0;
        }
    }

    Briefing_Screen_801375B4();

    if (D_800EC410_game.gameMode == 0x12) {
        D_800EC410_game.gameMode = 0x13;
    } else if (D_800EC410_game.gameMode == 0x17) {
        D_800EC410_game.gameMode = 0x18;
    } else {
        D_800EC410_game.gameMode = 0xB;
    }

    // copy the stage name into D_800EC410_game+0x8108 (the level select writes its
    // chosen level's name there too)
    id = Room_Stage_80010CC0(D_800EC410_game.room);
    c = D_8013B48C_stageNameIndex[id];
    if (c != -1) {
        src = Briefing_NthString_801361D8(D_8013AF50_stageNames, c);
        dst = D_800F4518_stageName;

        while (*src != 0) {
            *dst++ = *src++;
        }

        *dst = 0;
    }

    Stage_GetInfo_80097DEC(id, (void *)0x1F800000);
    D_800EC410_game.bestTime = *(s32 *)0x1F800000;
    DrawSync(0);
    VSync(0);
    return 0;
}

// The mode-8 intro screen Briefing_Main runs before the briefing. On exit it sets this room's Room_Kind bit in
// D_800DFEB8_briefedEras (func_800965BC); LevelSelect_EntryKind_80097798 returns 0 only while that bit is clear and the
// room's level is D_800B38B0_briefingStageByKind[kind].
s32 Briefing_Intro_80136A1C(void) {
    Buf8 rect;
    s32 n;
    s32 k;

    rect = D_8013AE30_clearRect;
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    SetGeomScreen(0x148);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060_roomGrid.fogScale = 0;
    D_800EC060_roomGrid.fogStart = 0x1000;
    D_800EC060_roomGrid.modelFarZ = 0x1000;
    DrawSync(0);
    Mem_Init_8008C0FC();
    D_8013B9D8_scriptCtl.pc = (u16 *)D_8013B2B0_introScriptDefault;
    D_8013B9D8_scriptCtl.unk48 = 0;
    n = 0;

    switch (Room_Kind_80010CA4(D_800EC410_game.room)) {
    case 2:
        n = 2;
        D_8013B9D8_scriptCtl.pc = (u16 *)D_8013B2EC_introScriptKind2;
        break;
    case 4:
        n = 4;
        D_8013B9D8_scriptCtl.pc = (u16 *)D_8013B328_introScriptKind4;
        break;
    case 5:
        n = 6;
        D_8013B9D8_scriptCtl.pc = (u16 *)D_8013B364_introScriptKind5;
        break;
    case 7:
        n = 8;
        D_8013B9D8_scriptCtl.pc = (u16 *)D_8013B3A0_introScriptKind7;
        break;
    case 10:
        n = 0xA;
        D_8013B9D8_scriptCtl.pc = (u16 *)D_8013B3DC_introScriptKind10;
        break;
    case 11:
        n = 0xC;
        D_8013B9D8_scriptCtl.pc = (u16 *)D_8013B450_introScriptPark;
        D_8013B9D8_scriptCtl.unk48 = 1;
        break;
    }

    D_8013AF04_introLoadList.file1 += n;
    D_8013AF04_introLoadList.file2 += n;
    Load_StartList_80011194(&D_8013AF04_introLoadList);
    D_8013B9D8_scriptCtl.clut = 0x3FDF;
    D_8013B9D8_scriptCtl.tpage = 6;
    D_8013B9D8_scriptCtl.scale = 0x10;
    // DRAWENV isbg (0x18) and r0/g0/b0 (0x19-0x1B)
    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    D_800EC410_game.db[1].draw.r0 = 0;
    D_800EC410_game.db[0].draw.r0 = 0;
    D_800EC410_game.db[1].draw.g0 = 0;
    D_800EC410_game.db[0].draw.g0 = 0;
    D_800EC410_game.db[1].draw.b0 = 8;
    D_800EC410_game.db[0].draw.b0 = 8;

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();

        if (Briefing_IntroUpdate_80137198() < 0) {
            break;
        }

        DrawSync(0);
        VSync(2);
        D_800EC410_game.frame++;

        if (D_8013AEE0_state == 1 || D_8013AEE0_state == 3) {
            k = D_8013B9D8_scriptCtl.wipePhase;
            if (k == 0) {
                Briefing_DrawBlackBackground_80139748();
                PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_8013B9D8_scriptCtl.wipePhase = 1;
                D_8013B9D8_scriptCtl.wipeBuf = D_800EC410_game.bufIdx;
            } else if (k == 1) {
                D_800EC410_game.db[1].draw.isbg = 0;
                D_800EC410_game.db[0].draw.isbg = 0;
                PutDispEnv(&D_800EC410_game.db[D_8013B9D8_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_8013B9D8_scriptCtl.wipeBuf ^ 1)].draw);
            } else if (k == 2) {
                PutDispEnv(&D_800EC410_game.db[D_8013B9D8_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_8013B9D8_scriptCtl.wipeBuf ^ 1)].draw);
                D_800EC410_game.db[1].draw.isbg = 1;
                D_800EC410_game.db[0].draw.isbg = 1;
                D_8013AEE0_state = k;
            }
        } else {
            PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
            PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        }

        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
    }

    func_800965BC(D_800EC410_game.room);
    return 0;
}

void Briefing_AnimateFaceTexture_80136EAC(void) {
    RECT16 r;
    u8 *p;
    AnimateFaceTextureTag *ot;
    s32 t;
    s32 k;
    AnimateFaceTextureDrawBuf *buf;

    p = D_800EC410_game.prim;
    t = D_8013BA34_scriptCtlCounter;
    buf = (AnimateFaceTextureDrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ot = &buf->ot[0xFFF];

    if (t == 4) {
        r.w = 0x10;
        r.h = 0x30;
        r.x = 0x1E0;
        r.y = 0x40;
        SetDrawMove((void *)p, (Rect *)&r, 0x1C0, 0xD0);
        {
            u32 tt = getaddr24(ot);
            setaddr24m(ot, (u32)p << 8);
            setaddr24(p, tt);
        }

        p += 0x18;
        r.w = 0x10;
        r.h = 0x10;
        r.x = 0x1E0;
        r.y = 0x70;
        SetDrawMove((void *)p, (Rect *)&r, 0x1E0, 0xC0);
        {
            u32 tt = getaddr24(ot);
            setaddr24m(ot, (u32)p << 8);
            setaddr24(p, tt);
        }

        p += 0x18;
        D_800EC410_game.prim = p;
        return;
    }

    k = 0;

    if ((u32)(t - 6) < 0x72A) {
        switch (t % 15) {
        case 0:
            k = 1;
            break;
        case 7:
            k = 2;
            break;
        }

        if (k != 0) {
            r.w = 0x10;
            r.h = 0x10;
            r.y = 0xC0;

            switch (k) {
            case 1:
                r.x = 0x1D0;
                break;
            case 2:
                r.x = 0x1E0;
                break;
            }

            SetDrawMove((void *)p, (Rect *)&r, 0x1E0, 0x70);
            {
                u32 tt = getaddr24(ot);
                setaddr24m(ot, (u32)p << 8);
                setaddr24(p, tt);
            }

            p += 0x18;
        }

        k = 0;

        switch (t % 60) {
        case 7:
        case 13:
            k = 1;
            break;
        case 10:
            k = 2;
            break;
        case 16:
            k = 3;
            break;
        }

        if (k != 0) {
            r.w = 0x10;
            r.h = 0x30;
            r.y = 0xD0;

            switch (k) {
            case 1:
                r.x = 0x1D0;
                break;
            case 2:
                r.x = 0x1E0;
                break;
            case 3:
                r.x = 0x1C0;
                break;
            }

            SetDrawMove((void *)p, (Rect *)&r, 0x1E0, 0x40);
            {
                u32 tt = getaddr24(ot);
                setaddr24m(ot, (u32)p << 8);
                setaddr24(p, tt);
            }

            p += 0x18;
        }
    }

    D_800EC414_gamePrim = p;
}

s32 Briefing_IntroUpdate_80137198(void) {
    s32 n;
    s32 x;
    s32 y;
    TileW *t;

    switch (D_8013AEE0_state) {
    case 0:
        if (D_8013B4B4_introLoading != 0 && Load_Poll_800116C0() < 0) {
            Sound_StopSEResetVolume_80086248();
            D_8013B4B4_introLoading = 0;
        }

        D_8013B4B6_introWaitTimer += 2;
        if (D_8013B4B6_introWaitTimer < 0x79) {
            return 0;
        }

        if (D_8013B4B4_introLoading != 0) {
            return 0;
        }

        D_8013B4B6_introWaitTimer = 0;

        if (Room_Kind_80010CA4(D_800EC410_game.room) == 10) {
            n = 2;
        } else {
            n = 1;
        }

        Briefing_LoadModels_80138138(n);

        if (D_8013B9D8_scriptCtl.unk48 != 0) {
            Briefing_BindExtraModel_801380DC();
        }

        Briefing_SetCounterLimits_80138118();
        Briefing_RunScript_801385B0();
        Briefing_LookAt_80136000(&D_8013B9D8_scriptCtl.eye, &D_8013B9D8_scriptCtl.target);
        RoomModels_Draw_80016F54();
        Briefing_UpdateModels_801399DC((UpdateModelsItem *)D_8013B730_models);
        D_8013AEE0_state = 1;
        D_8013B9D8_scriptCtl.wipePhase = 0;
        D_8013B9D8_scriptCtl.wipeStep = 0;
        Sound_PlaySE_800878D0(0xAC);
        return 0;
    case 1:
        y = D_8013B9D8_scriptCtl.wipeStep;
        if (y < 6) {
            x = y * 192 / 5;
            if (x > 0xC0) {
                x = 0xC0;
            }

            y = 2;
        } else {
            x = 0xC0;
            y = (y - 5) * 30;
            if (y > 0x80) {
                y = 0x80;
            }
        }

        Briefing_DrawOpenWipe_80139FF0(x, y);

        if (++D_8013B9D8_scriptCtl.wipeStep >= 11) {
            D_8013B9D8_scriptCtl.wipePhase = 2;
        }

        return 0;
    case 2:
        if ((D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x860) || (s16)*D_8013B9D8_scriptCtl.pc == 0x3FC0) {
            Sound_PlaySE_800878D0(0xAD);
            D_8013B4B4_introLoading = 1;
            D_8013AEE0_state = 3;
            D_8013B9D8_scriptCtl.wipePhase = 0;
            D_8013B9D8_scriptCtl.wipeStep = 10;
        }
        break;
    case 3:
        if (D_8013B9D8_scriptCtl.wipePhase < 2) {
            y = D_8013B9D8_scriptCtl.wipeStep;
            if (y < 6) {
                x = y * 192 / 5;
                if (x > 0xC0) {
                    x = 0xC0;
                }

                y = 2;
            } else {
                x = 0xC0;
                y = (y - 5) * 30;
                if (y > 0x80) {
                    y = 0x80;
                }
            }

            Briefing_DrawCloseWipe_8013A144(x, y);
        }

        if (--D_8013B9D8_scriptCtl.wipeStep < 0) {
            Sound_StopAndUnload_800870A8(1);
            return -1;
        }

        return 0;
    }

    Briefing_RunScript_801385B0();
    Briefing_LookAt_80136000(&D_8013B9D8_scriptCtl.eye, &D_8013B9D8_scriptCtl.target);
    RoomModels_Draw_80016F54();
    Briefing_UpdateModels_801399DC((UpdateModelsItem *)D_8013B730_models);

    if (Room_Kind_80010CA4(D_800EC410_game.room) == 10) {
        Briefing_AnimateFaceTexture_80136EAC();
    }

    t = D_800EC410_game.prim;
    t->len = 3;
    t->rgbc = 0;
    ((u8 *)t)[7] = 0x60;
    t->xy = 0;
    t->wh = 0x1000180;
    { DrawBackgroundImageDrawBuf *b = (DrawBackgroundImageDrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot; addpIntroUpdate(&b->ot[0xFFF], t); }
    t++;
    D_800EC410_game.prim = t;
    Briefing_DrawScanlines_8013A3F4();
    return 0;
}

// The briefing screen loop (Natalie in the running game: 2026-10-08-ingame-tests-round1/q4-verdicts.tsv). Runs for every briefing
// mode; PCSX-Redux showed "This stage has been COMPLETED" with monkey and coin
// counts (mode 0xA), "TIME ATTACK! Capture N monkeys, Beat the best time"
// (0x12) and "-RULE- First to goal wins." (race). Per-frame work is
// Briefing_ScreenUpdate_80137C88.
s32 Briefing_Screen_801375B4(void) {
    Buf8 rect;
    s32 k;
    s32 j;
    void *ptr;
    s32 a;
    Range *r;
    s32 v;

    rect = D_8013AE30_clearRect;
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    SetGeomScreen(0x148);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060_roomGrid.fogScale = 0;
    D_800EC060_roomGrid.fogStart = 0x1000;
    D_800EC060_roomGrid.modelFarZ = 0x1000;
    DrawSync(0);
    Mem_Init_8008C0FC();
    Briefing_InitSwirlMesh_8013A82C();

    switch (D_800EC410_game.room) {
    case 0x13:
    case 0x24:
        D_8013AEE4_screenLoadList.file0 = 0x1B;
        D_8013AEE4_screenLoadList.file2 = 0x26;
        D_8013B9D8_scriptCtl.pc = (u16 *)D_8013B1D0_scriptRace;
        break;
    case 0x2D:
    case 0x3F:
    case 0x45:
    case 0x57:
        if (D_800EC410_game.gameMode == 0x12 || Save_StageStatus_80096660(Room_Stage_80010CC0(D_800EC410_game.room)) > 0) {
            D_8013B9D8_scriptCtl.pc = (u16 *)D_8013B090_script;
        } else {
            D_8013AEE4_screenLoadList.file2 = 0x27;
            D_8013B9D8_scriptCtl.pc = (u16 *)D_8013B130_scriptNotCleared;
        }
        break;
    default:
        D_8013B9D8_scriptCtl.pc = (u16 *)D_8013B090_script;
        break;
    }

    Load_StartList_80011194(&D_8013AEE4_screenLoadList);
    D_800EC410_game.bufIdx = 0;
    D_8013B9D8_scriptCtl.clut = 0x1B;
    D_8013B9D8_scriptCtl.tpage = 0x26;
    D_8013B9D8_scriptCtl.scale = 0x10;
    D_8013B9D8_scriptCtl.counterFlags = 0;
    // DRAWENV isbg (0x18) and r0/g0/b0 (0x19-0x1B)
    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    D_800EC410_game.db[1].draw.r0 = 0;
    D_800EC410_game.db[0].draw.r0 = 0;
    D_800EC410_game.db[1].draw.g0 = 0;
    D_800EC410_game.db[0].draw.g0 = 0;
    D_800EC410_game.db[1].draw.b0 = 8;
    D_800EC410_game.db[0].draw.b0 = 8;
    D_800EC410_game.ultraTime = -1;

    if (D_800EC410_game.gameMode == 0x12) {
        a = Room_Stage_80010CC0(D_800EC410_game.room);
        r = (Range *)TimeAttack_RankTimes_80097F40(a);
        Stage_GetInfo_80097DEC(a, (void *)0x1F800000);
        D_800EC410_game.nextRankTime = r->bronzeTime;
        v = *(s32 *)0x1F800000;
        if (v != -1) {
            if (r->goldTime >= v) {
                D_800EC410_game.nextRankTime = -1;
                D_800EC410_game.ultraTime = r->ultraTime;
            } else if (r->silverTime >= v) {
                D_800EC410_game.nextRankTime = r->goldTime;
            } else if (r->bronzeTime >= v) {
                D_800EC410_game.nextRankTime = r->silverTime;
            }
        }
    } else {
        D_800EC410_game.nextRankTime = -1;
    }
    while (1) {
        Pad_Update_80013254(0);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        Gfx_SwapBuffers_8005DF78();
        D_8013B9D8_scriptCtl.ot = (u32 *)((u8 *)&D_800EC410_game + D_800EC410_game.bufIdx * sizeof(ScreenDrawBuf) + 0x4080);
        D_800EC410_game.frame++;
        DebugText_Reset_8008C470();
        Player_SetEyeTexture_80067C68(0);

        if (Briefing_ScreenUpdate_80137C88() < 0) {
            break;
        }

        DrawSync(0);
        VSync(2);

        switch (D_8013AEE0_state) {
        case 1:
            k = D_8013B9D8_scriptCtl.wipePhase;
            if (k == 0) {
                Briefing_DrawBlackBackground_80139748();
                PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_8013B9D8_scriptCtl.wipePhase = 1;
                D_8013B9D8_scriptCtl.wipeBuf = D_800EC410_game.bufIdx;
            } else if (k == 1) {
                D_800EC410_game.db[1].draw.isbg = 0;
                D_800EC410_game.db[0].draw.isbg = 0;
                PutDispEnv(&D_800EC410_game.db[D_8013B9D8_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_8013B9D8_scriptCtl.wipeBuf ^ 1)].draw);
            } else if (k == 2) {
                PutDispEnv(&D_800EC410_game.db[D_8013B9D8_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_8013B9D8_scriptCtl.wipeBuf ^ 1)].draw);
                D_800EC410_game.db[1].draw.isbg = 1;
                D_800EC410_game.db[0].draw.isbg = 1;
                D_8013AEE0_state = k;
            }
            break;
        case 3:
            j = D_8013B9D8_scriptCtl.wipePhase;
            if (j == 0) {
                PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_800EC410_game.db[1].draw.isbg = 0;
                D_800EC410_game.db[0].draw.isbg = 0;
                D_8013B9D8_scriptCtl.wipePhase = 1;
                D_8013B9D8_scriptCtl.wipeBuf = D_800EC410_game.bufIdx;
            } else if (j == 1) {
                PutDispEnv(&D_800EC410_game.db[D_8013B9D8_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_8013B9D8_scriptCtl.wipeBuf ^ 1)].draw);
            } else if (j == 2) {
                PutDispEnv(&D_800EC410_game.db[D_8013B9D8_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_8013B9D8_scriptCtl.wipeBuf ^ 1)].draw);
            }
            break;
        default:
            PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
            PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
            break;
        }

        DrawOTag(&((ScreenDrawBuf *)((u8 *)&D_800EC410_game + D_800EC410_game.bufIdx * sizeof(ScreenDrawBuf)))->ot[0xFFF + 4]);
        DrawOTag((u8 *)&D_800EC410_game + D_800EC410_game.bufIdx * sizeof(ScreenDrawBuf) + 0x4080);
        Cd_Manage_800125B8();
    }

    DrawSync(0);
    VSync(0);
    return 0;
}

s32 Briefing_ScreenUpdate_80137C88(void) {
    SVECTOR sv;
    s32 x;
    s32 y;

    switch (D_8013AEE0_state) {
    case 0:
        if (D_8013B4BC_loading != 0 && Load_Poll_800116C0() < 0) {
            Sound_StopSEResetVolume_80086248();
            D_8013B4BC_loading = 0;
        }

        D_8013B4BE_waitTimer += 2;
        if (D_8013B4BE_waitTimer < 0x79) {
            return 0;
        }

        if (D_8013B4BC_loading != 0) {
            return 0;
        }

        D_8013B4BE_waitTimer = 0;
        Briefing_LoadModels_80138138(2);

        switch (D_800EC410_game.gameMode) {
        case 0xB:
            break;
        case 0x12:
            ((Cfg *)&D_8013AF24_textEvents)->unk4 = 3;
            break;
        case 0x17:
            ((Cfg *)&D_8013AF24_textEvents)->unk4 = 4;
            ((Cfg *)&D_8013AF24_textEvents)->unkC = 5;
            ((Cfg *)&D_8013AF24_textEvents)->unk14 = 6;
            ((Cfg *)&D_8013AF24_textEvents)->event3Type = -1;

            switch (D_800EC410_game.stage) {
            case 7:
                D_800EC410_game.selEra = 2;
                D_800EC410_game.selStage = 0;
                break;
            case 0xE:
                D_800EC410_game.selEra = 5;
                D_800EC410_game.selStage = 0;
                break;
            }
            break;
        }

        Briefing_RunScript_801385B0();
        Briefing_LookAt_80136000(&D_8013B9D8_scriptCtl.eye, &D_8013B9D8_scriptCtl.target);
        Briefing_UpdateModels_801399DC((UpdateModelsItem *)D_8013B730_models);
        D_8013AEE0_state = 1;
        D_8013B9D8_scriptCtl.wipePhase = 0;
        D_8013B9D8_scriptCtl.wipeStep = 0;
        Sound_PlaySE_800878D0(0xAC);
        return 0;
    case 1:
        y = D_8013B9D8_scriptCtl.wipeStep;
        if (y < 6) {
            x = y * 192 / 5;
            if (x > 0xC0) {
                x = 0xC0;
            }

            y = 2;
        } else {
            x = 0xC0;
            y = (y - 5) * 30;
            if (y > 0x80) {
                y = 0x80;
            }
        }

        Briefing_DrawOpenWipe_80139FF0(x, y);

        if (++D_8013B9D8_scriptCtl.wipeStep >= 11) {
            D_8013B9D8_scriptCtl.wipePhase = 2;
        }

        return 0;
    case 2:
        if ((D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x860) || (s16)*D_8013B9D8_scriptCtl.pc == 0x3FC0) {
            Sound_PlaySE_800878D0(0xAD);
            D_8013B4BC_loading = 2;
            D_8013AEE0_state = 3;
            D_8013B9D8_scriptCtl.wipePhase = 0;
            D_8013B9D8_scriptCtl.wipeStep = 10;
        }
        break;
    case 3:
        if (D_8013B4BC_loading == 1 && Load_Poll_800116C0() < 0) {
            D_8013B4BC_loading = 0;
        }

        if (D_8013B9D8_scriptCtl.wipePhase < 2) {
            y = D_8013B9D8_scriptCtl.wipeStep;
            if (y < 6) {
                x = y * 192 / 5;
                if (x > 0xC0) {
                    x = 0xC0;
                }

                y = 2;
            } else {
                x = 0xC0;
                y = (y - 5) * 30;
                if (y > 0x80) {
                    y = 0x80;
                }
            }

            Briefing_DrawCloseWipe_8013A144(x, y);

            if (--D_8013B9D8_scriptCtl.wipeStep < 0) {
                D_8013B9D8_scriptCtl.wipePhase = 2;
                Load_StartTable_80011104(1, D_800EC410_game.room);
                D_8013B4BC_loading = 1;

                if (D_800EC410_game.room != 0x13 && D_800EC410_game.room != 0x24) {
                    Sound_StopAndUnload_800870A8(1);
                }
            }
        }

        if (D_8013B4BC_loading == 0) {
            D_8013B4BC_loading = 1;
            return -1;
        }

        return 0;
    }

    Briefing_RunScript_801385B0();
    Briefing_LookAt_80136000(&D_8013B9D8_scriptCtl.eye, &D_8013B9D8_scriptCtl.target);
    Briefing_UpdateModels_801399DC((UpdateModelsItem *)D_8013B730_models);
    Briefing_DrawSwirl_8013AB40();
    return 0;
}

// ---- Models ---------------------------------------------------------------

void Briefing_BindExtraModel_801380DC(void) {
    Unk80154000 *s = (Unk80154000 *)0x80154000;

    RoomModel_Bind_80015C54((void *)((u8 *)D_800B4E24_roomModels + 0x80), &s->words[s->extraModelOfs]);
}

// Stores the 0x80154000 file's section at word 13 in D_8013BA08_scriptCtlCounterLimits; nothing else in the module reads it.
void Briefing_SetCounterLimits_80138118(void) {
    Struct80154000 *p = (Struct80154000 *)0x80154000;
    D_8013BA08_scriptCtlCounterLimits = (u32 *)((u32)p + (p->unk34 << 2));
}

s32 Briefing_LoadModels_80138138(s32 n) {
    u32 *base = (u32 *)0x80154000;
    u32 *q;
    s32 i;
    RoomModel *nd;
    RoomModel *arr;

    D_800EC410_game.modelTable = base + (u16)base[11];
    D_800EC410_game.modelPlacements = base + (u16)base[12] + 1;
    D_800EC410_game.modelCount = *(base + (u16)base[12]);
    Room_SetAreaBoxes_800433A0(0);
    // arr is never read; the extra temp changes register allocation, needed for the byte match
    D_800B4E24_roomModels = arr = Mem_Smalloc_8008C17C((D_800EC410_game.modelCount + 1) << 5);

    for (i = 0; i < D_800EC410_game.modelCount; i++) {
        D_800B4E24_roomModels[i].posX = ((Rec *)D_800EC410_game.modelPlacements)[i].x;
        D_800B4E24_roomModels[i].posZ = ((Rec *)D_800EC410_game.modelPlacements)[i].z;
        D_800B4E24_roomModels[i].posY = ((Rec *)D_800EC410_game.modelPlacements)[i].y;
        D_800B4E24_roomModels[i].areaMask = 0;
        RoomModel_Bind_80015C54(&D_800B4E24_roomModels[i], (u32 *)D_800EC410_game.modelTable + (u16)((u32 *)D_800EC410_game.modelTable)[((Rec *)D_800EC410_game.modelPlacements)[i].model + 1]);
        nd = (RoomModel *)((i << 5) + (u32)D_800B4E24_roomModels);
        nd->rotOrMtx = ((Rec *)D_800EC410_game.modelPlacements)[i].rot;
        *nd->model &= 0xFFFF1FFF;
        nd->areaMask = 0xFFFF;
    }

    for (i = 0; i < n; i++) {
        Model_Bind_80015AE0(&((Item *)&D_8013B730_models)[i], base + (u16)base[i + 1]);
        q = (u32 *)(((u16)base[i + 6] << 2) + (u32)base);
        ((Item *)&D_8013B730_models)[i].animData = q + *q + 1;
        ((Item *)&D_8013B730_models)[i].anims = base + (u16)base[i + 6] + 1;
        ((Item *)&D_8013B730_models)[i].animFrame = 0;
        ((Item *)&D_8013B730_models)[i].anim = 0;
        ((Item *)&D_8013B730_models)[i].loopAnim = 0;
        ((Item *)&D_8013B730_models)[i].flags = 0;
        ((Item *)&D_8013B730_models)[i].dirX = 0;
        ((Item *)&D_8013B730_models)[i].dirY = 0;
        ((Item *)&D_8013B730_models)[i].dirZ = -0x1000;
    }

    return 0;
}

// ---- Script ---------------------------------------------------------------

// Unreferenced: blinks a 56x13 sprite at one of three random rows (y 0x3C + 40*i), re-picked every 20-220 frames.
s32 Briefing_DrawBlinkSprite_80138370(void) {
    u8 *p;
    s32 k;
    s16 t;
    u16 r;

    if (D_8013B4C8_blinkTimer > 0) {
        t = D_8013B4C8_blinkTimer - 1;
        D_8013B4C8_blinkTimer = t;

        if (t % 10 >= 6) {
            return 0;
        }
    } else {
        r = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = r;
        D_8013B4C6_blinkRow = (r >> 8) % 3U;
        r = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = r;
        D_8013B4C8_blinkTimer = ((u16)((r >> 8) % 11U) + 1) * 20;
    }

    k = D_8013B4C6_blinkRow + 2;
    if (k >= 3) {
        k = D_8013B4C6_blinkRow - 1;
    }

    p = D_800EC410_game.prim;
    *(u32 *)&((Sprt *)p)->r = 0x808080;
    ((Sprt *)p)->len = 4;
    ((Sprt *)p)->code = 0x64;
    ((Sprt *)p)->x = D_8013B4C0_blinkX[D_8013B4C6_blinkRow];
    ((Sprt *)p)->y = D_8013B4C6_blinkRow * 40 + 0x3C;
    ((Sprt *)p)->v = k * 13 - 0x50;
    ((Sprt *)p)->w = 0x38;
    ((Sprt *)p)->h = 0xD;
    ((Sprt *)p)->u = 0;
    ((Sprt *)p)->clut = 0x5B;
    {
        DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        Tag *ot = buf->ot;
        addp(ot, p);
    }

    p += sizeof(Sprt);
    ((DrMode *)p)->len = 1;
    ((DrMode *)p)->mode = 0xE100020D;
    {
        DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        Tag *ot = buf->ot;
        addp(ot, p);
    }

    D_800EC410_game.prim = p + sizeof(DrMode);
    return 0;
}

// Runs the u16 briefing script, steps the eye/target lerps, then draws the enabled events.
void Briefing_RunScript_801385B0(void) {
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
    s32 w;
    s32 m;

    s = &D_8013B9D8_scriptCtl;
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
                D_8013B730_models[n].posToX = *pc++;
                D_8013B730_models[n].posToY = *pc++;
                D_8013B730_models[n].posToZ = *pc++;
                D_8013B730_models[n].posSteps = *pc;
                break;
            case 17:
                pc++;
                D_8013B9D8_scriptCtl.eye.vx = *pc++;
                D_8013B9D8_scriptCtl.eye.vy = *pc++;
                D_8013B9D8_scriptCtl.eye.vz = *pc;
                break;
            case 16:
                pc++;
                D_8013B9D8_scriptCtl.target.vx = *pc++;
                D_8013B9D8_scriptCtl.target.vy = *pc++;
                D_8013B9D8_scriptCtl.target.vz = *pc;
                break;
            case 19:
                pc++;
                D_8013B9D8_scriptCtl.eyeToX = *pc++;
                D_8013B9D8_scriptCtl.eyeToY = *pc++;
                D_8013B9D8_scriptCtl.eyeToZ = *pc++;
                D_8013B9D8_scriptCtl.eyeSteps = *pc;
                break;
            case 18:
                pc++;
                D_8013B9D8_scriptCtl.targetToX = *pc++;
                D_8013B9D8_scriptCtl.targetToY = *pc++;
                D_8013B9D8_scriptCtl.targetToZ = *pc++;
                D_8013B9D8_scriptCtl.targetSteps = *pc;
                break;
            }
            break;
        case 0x80:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_8013B730_models[n].dirToX = *pc++;
                D_8013B730_models[n].dirToY = *pc++;
                D_8013B730_models[n].dirToZ = *pc++;
                D_8013B730_models[n].dirSteps = *pc;
            }
            break;
        case 0x0:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_8013B730_models[n].flags = *pc;
            }
            break;
        case 0x140:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_8013B730_models[n].loopAnim = *pc;
            }
            break;
        case 0x180:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                k = (s16)*pc;
                D_8013B730_models[n].anim = k;
                D_8013B730_models[n].animFrame = D_8013B730_models[n].anims[k].start;
                D_8013B730_models[n].loopAnim = k;
            }
            break;
        case 0x1C0:
            pc++;
            D_8013B9D8_scriptCtl.wait = (s16)*pc;
            break;
        case 0x200:
            if (D_8013B9D8_scriptCtl.wait != 0) {
                D_8013B9D8_scriptCtl.wait--;
                goto done;
            }
            break;
        case 0xC0:
            pc++;
            D_8013AF24_textEvents[(s16)*pc].enabled = 1;
            break;
        case 0x240:
            D_8013B9D8_scriptCtl.loopPc = pc + 1;
            break;
        case 0x280:
            pc = D_8013B9D8_scriptCtl.loopPc;
            goto done;
        case 0x300:
            D_8013B9D8_scriptCtl.counterFlags = 1;
            break;
        case 0x340:
            if (!(D_8013B9D8_scriptCtl.counterFlags & 2)) {
                D_8013B9D8_scriptCtl.wait--;
                goto done;
            }
            break;
        case 0x380:
            if ((u32)D_8013B9D8_scriptCtl.counter < (s16)pc[1]) {
                goto done;
            }

            pc++;
            break;
        case 0x3C0:
            w = D_800EC410_game.room;
            if (w == 0x13 || w == 0x24) {
                Cd_PlayXA_80011F6C(0x28);
            } else {
                m = 0;

                switch (Room_Kind_80010CA4(w)) {
                case 2:
                    m = 1;
                    break;
                case 4:
                    m = 2;
                    break;
                case 5:
                    m = 3;
                    break;
                case 7:
                    m = 4;
                    break;
                case 10:
                    m = 5;
                    break;
                case 11:
                    m = 6;
                    break;
                }

                Cd_PlayXA_80011F6C(m | 0x10);
            }
            break;
        }

        pc++;
    }
done:
    D_8013B9D8_scriptCtl.pc = pc;
    d = D_8013B9D8_scriptCtl.eyeSteps;
    if (d > 0) {
        s32 dx, dy, dz;
        dx = (D_8013B9D8_scriptCtl.eyeToX - D_8013B9D8_scriptCtl.eye.vx) / d;
        dy = (D_8013B9D8_scriptCtl.eyeToY - D_8013B9D8_scriptCtl.eye.vy) / d;
        dz = (D_8013B9D8_scriptCtl.eyeToZ - D_8013B9D8_scriptCtl.eye.vz) / d;
        D_8013B9D8_scriptCtl.eyeSteps = --d;
        D_8013B9D8_scriptCtl.eye.vx += dx;
        D_8013B9D8_scriptCtl.eye.vy += dy;
        D_8013B9D8_scriptCtl.eye.vz += dz;
    }

    d = D_8013B9D8_scriptCtl.targetSteps;
    if (d > 0) {
        s32 dx, dy, dz;
        dx = (D_8013B9D8_scriptCtl.targetToX - D_8013B9D8_scriptCtl.target.vx) / d;
        dy = (D_8013B9D8_scriptCtl.targetToY - D_8013B9D8_scriptCtl.target.vy) / d;
        dz = (D_8013B9D8_scriptCtl.targetToZ - D_8013B9D8_scriptCtl.target.vz) / d;
        D_8013B9D8_scriptCtl.targetSteps = --d;
        D_8013B9D8_scriptCtl.target.vx += dx;
        D_8013B9D8_scriptCtl.target.vy += dy;
        D_8013B9D8_scriptCtl.target.vz += dz;
    }

    for (e = D_8013AF24_textEvents; e->enabled >= 0; e++) {
        if ((u8)e->enabled == 0) {
            continue;
        }

        D_8013B9D8_scriptCtl.x = e->x;
        D_8013B9D8_scriptCtl.y = e->y;

        switch (e->type) {
        case 0:
            Briefing_DrawStageInfo_80139248();
            break;
        case 1:
            break;
        case 2:
            if (D_800EC410_game.frame % 30 < 15) {
                Briefing_DrawBanner_80139508();

                if (D_800F4410_gameHi.room != 0x13 && D_800F4410_gameHi.room != 0x24 && D_800EC410_game.frame % 30 == 0) {
                    Sound_PlaySE_800878D0(0xAF);
                }
            }
            break;
        }
    }
}

// ---- Screen parts ---------------------------------------------------------

void Briefing_DrawCounts_80138E04(void) {
    Scratch *sc = (Scratch *)0x1F800000;
    TpSprt *p;
    u8 *buf;
    s16 n;

    n = sc->monkeysCaught;
    buf = sc->buf;
    FMT2(buf, n, sc->stageMonkeys);
    D_8013B9D8_scriptCtl.x = 0x40;
    D_8013B9D8_scriptCtl.y = 0xC8;
    Briefing_DrawText_80139660(buf);
    FMT(buf, Save_StageCoins_80098090(Room_Stage_80010CC0(D_800EC410_game.room)), sc->coinTotal);
    D_8013B9D8_scriptCtl.x = 0xB4;
    D_8013B9D8_scriptCtl.y = 0xC8;
    Briefing_DrawText_80139660(buf);
    p = D_800EC410_game.prim;
    p->len = 5;
    p->code = 0x65;
    p->mode = 0xE100023D;
    p->x = 0x94;
    p->u = 0x80;
    p->y = 0xC0;
    p->v = 0x60;
    p->clut = 0x7177;
    p->w = 0x20;
    p->h = 0x20;
    addp(D_8013B9D8_scriptCtl.ot, p);
    p++;
    p->mode = 0xE100022F;
    p->u = 0xA0;
    p->v = 0x40;
    p->len = 5;
    p->code = 0x65;
    p->x = 0x20;
    p->y = 0xC0;
    p->clut = 0x3A7F;
    p->w = 0x20;
    p->h = 0x20;
    addp(D_8013B9D8_scriptCtl.ot, p);
    p++;
    D_800EC410_game.prim = p;
}

// Draws up to `n` lines (at most 3), each {message index, x, y}; a negative index ends the
// list. Messages come from D_8013B4CC_messages: 0 "Capture", 1/2 "monkeys",
// 3 "remaining", 4 "This stage has been", 5 "CLEARED", 6 "more monkeys",
// 7 "COMPLETED", 8 "Beat the best time.", 9 "-RULE-", 10 "First to goal wins." (ending in glyph 0xAC,
// which is '.': the EXE's "Now Loading" ends in AC AC AC; 0x7E is '!'), 11 "Go catch Specter.", 12 "Monkey", 13 "Specter Coin".
void Briefing_DrawLines_8013912C(TriEntry *lines, s32 n) {
    if ((n > 0) && (lines[0].message >= 0)) {
        D_8013B9D8_scriptCtl.x = lines[0].x;
        D_8013B9D8_scriptCtl.y = lines[0].y;
        Briefing_DrawText_80139660((void *)Briefing_NthString_801361D8((u8 *)&D_8013B4CC_messages, (s32)lines[0].message));

        if ((n >= 2) && (lines[1].message >= 0)) {
            D_8013B9D8_scriptCtl.x = lines[1].x;
            D_8013B9D8_scriptCtl.y = lines[1].y;
            Briefing_DrawText_80139660((void *)Briefing_NthString_801361D8((u8 *)&D_8013B4CC_messages, (s32)lines[1].message));

            if ((n >= 3) && (lines[2].message >= 0)) {
                D_8013B9D8_scriptCtl.x = lines[2].x;
                D_8013B9D8_scriptCtl.y = lines[2].y;
                Briefing_DrawText_80139660((void *)Briefing_NthString_801361D8((u8 *)&D_8013B4CC_messages, (s32)lines[2].message));
            }
        }
    }
}

void Briefing_DrawStageInfo_80139248(void) {
    DrawStageInfoScratch *sc;
    s32 lvl;
    s32 v;
    s32 r;
    s32 g;
    s32 x;
    u8 *q;
    u16 m;

    m = D_800EC410_game.room;
    if (m == 0x13 || m == 0x24) {
        Briefing_DrawLines_8013912C((TriEntry *)D_8013B608_linesRaceRule, 3);
        return;
    }

    sc = (DrawStageInfoScratch *)0x1F800000;
    lvl = Room_Stage_80010CC0(m);
    Stage_GetInfo_80097DEC(lvl, sc);

    switch (D_800EC410_game.gameMode) {
    case 0xA:
        switch ((s16)sc->clearStatus) {
        case 0:
            if (lvl == 0x11 || (u32)(lvl - 0x16) < 9) {
                Briefing_DrawLines_8013912C((TriEntry *)D_8013B5D2_linesCatchSpecter, 2);
            } else if ((s16)sc->monkeysCaught > 0) {
                v = (s16)sc->monkeysToCatch - (s16)sc->monkeysCaught;
                Briefing_DrawLines_8013912C((TriEntry *)D_8013B58A_linesRemaining, 3);
                Briefing_DrawBigNumber_8013982C(0x30, 0x58, v);
            } else {
                v = (s16)sc->monkeysToCatch;
                Briefing_DrawLines_8013912C((TriEntry *)D_8013B578_linesCapture, 3);
                Briefing_DrawBigNumber_8013982C(0x80, 0x58, v);
            }
            break;
        case 1:
            Stage_GetInfo_80097DEC(0x18, sc->stage18);

            if ((s16)sc->stage18Status > 0) {
                v = (s16)sc->stageMonkeys - (s16)sc->monkeysCaught;
                Briefing_DrawLines_8013912C((TriEntry *)D_8013B5AE_linesCaptureMore, 3);
                Briefing_DrawBigNumber_8013982C(0x90, 0x58, v);
            } else {
                Briefing_DrawLines_8013912C((TriEntry *)D_8013B59C_linesCleared, 2);
                D_8013B82A_model1Flags = 0;
            }
            break;
        case 2:
            Briefing_DrawLines_8013912C((TriEntry *)D_8013B5C0_linesCompleted, 2);
            D_8013B82A_model1Flags = 0;
            break;
        }

        Briefing_DrawCounts_80138E04();
        break;
    case 0x14:
        break;
    case 0x12:
        v = (s16)sc->monkeysToCatchTimeAttack;
        Briefing_DrawLines_8013912C((TriEntry *)D_8013B578_linesCapture, 3);
        Briefing_DrawBigNumber_8013982C(0x80, 0x58, v);
        r = TimeAttack_RankTimes_80097F40(lvl);
        g = D_800EC410_game.nextRankTime;
        if (g != -1) {
            q = D_8013B578_linesCapture + 0x7E;
            Briefing_DrawLines_8013912C((TriEntry *)q, 1);
            x = Font_StringWidth_800822C4((s32)Briefing_NthString_801361D8(D_8013B4CC_messages, *(s16 *)(D_8013B578_linesCapture + 0x7E)));
            Hud_DrawTime_8005F9A8(((s16 *)q)[1] + x + 0x18, 0xC0, g);
            Hud_DrawRankIcon_8005F6BC(((s16 *)q)[1] + x, 0xB8, g, r);
        }
        break;
    }
}

void Briefing_DrawBanner_80139508(void) {
    DrawBannerTpSprt *p = D_800EC410_game.prim;
    u32 *ot = D_800EC410_game.ot;

    p->xy = 0x1E001E;

    switch (D_800EC410_game.room) {
    case 0x13:
        p->xy = 0x1E003E;
        p->len = 5;
        p->code = 0x67;
        p->mode = 0xE100022A;
        p->uv = 0;
        p->clut = 0x3C2B;
        p->wh = 0x3000C0;
        break;
    case 0x24:
        p->xy = 0x1E003E;
        p->len = 5;
        p->code = 0x67;
        p->uv = 0x4000;
        p->mode = 0xE100022A;
        p->clut = 0x3C6B;
        p->wh = 0x3000C0;
        break;
    default:
        p->len = 5;
        p->mode = 0xE100022B;
        p->code = 0x65;
        p->wh = 0x200100;
        p->xy = 0x1E001E;

        switch (D_800EC410_game.gameMode) {
        case 0xA:
            p->uv = 0;
            p->clut = 0x3C37;
            break;
        case 0x12:
            p->uv = 0x2000;
            p->clut = 0x3637;
            break;
        }
        break;
    }

    addPrim24(ot, p);
    p++;
    (*(DrawBannerTpSprt **)&D_800EC414_gamePrim) = p;
}

// Draws a glyph string (letters = ASCII - 0x31) at D_8013B9D8_scriptCtl with
// the 16x16 font, advancing by D_8013B61C_glyphWidths.
void Briefing_DrawText_80139660(u8 *text) {
    Packet *p = (*(Packet **)&D_800EC414_gamePrim);
    s32 x = D_8013B9D8_scriptCtl.x, y = D_8013B9D8_scriptCtl.y;
    u32 ch;

    while ((ch = *text) != 0) {
        u32 *ot;

        p->color = 0x404040;
        p->len = 5;
        p->mode = (D_8013B9D8_scriptCtl.tpage & 0x9FF) | 0xE1000200;
        ((u8 *)&p->color)[3] = 0x66;
        p->x = x;
        p->y = y;
        p->u = (ch & 15) << 4;
        p->v = ch & 0xF0;
        p->clut = D_8013B9D8_scriptCtl.clut;
        p->w = 16;
        p->h = 16;
        ot = D_8013B9D8_scriptCtl.ot;
        addPrim24(ot, p);
        p++;
        text++;
        x += D_8013B61C_glyphWidths[ch];
    }

    D_8013B9D8_scriptCtl.x = x;
    (*(Packet **)&D_800EC414_gamePrim) = p;
}

// Full-screen black tile at the back of the ordering table, plus a draw-mode
// packet from main's SetDrawStp.
void Briefing_DrawBlackBackground_80139748(void) {
    Tile *p = (Tile *)D_800EC410_game.prim;

    p->len = 3;
    *(u32 *)&p->r = 0;
    p->code = 0x60;
    p->x = 0;
    p->y = 0;
    p->w = 0x180;
    p->h = 0x100;
    {
        DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        Tag *ot = &buf->ot[4095];
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)p << 8);
        setaddr24(p, t);
    }

    p++;
    SetDrawStp(p, 1);
    {
        DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        Tag *ot = &buf->ot[4095];
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)p << 8);
        setaddr24(p, t);
    }

    D_800EC410_game.prim = (u8 *)p + 0xC;
}

void Briefing_DrawBigNumber_8013982C(s32 x, s32 y, s32 n) {
    TpSprt *p;
    u32 *ot;
    s32 d;
    s32 q;

    if (D_8013B71C_countUp >> 1 < n) {
        n = D_8013B71C_countUp >> 1;
        D_8013B71C_countUp++;
    }

    p = D_800EC410_game.prim;
    ot = D_800EC410_game.ot;
    p->len = 5;
    p->mode = 0xE100024B;
    p->code = 0x65;
    p->x = x;
    p->y = y;
    p->w = 0x18;
    p->h = 0x20;
    q = n / 10;
    q = q ? q - 1 : 10;
    p->clut = 0x3677;
    p->u = (q % 3) * 24;
    p->v = (q / 3) * 32 + 0x40;
    addpDrawBackgroundImage(ot, p);
    p++;
    x += 0x18;
    p->len = 5;
    p->mode = 0xE100024B;
    p->code = 0x65;
    p->x = x;
    p->y = y;
    p->w = 0x18;
    p->h = 0x20;
    d = n % 10;
    d = d ? d - 1 : 9;
    p->clut = 0x3677;
    p->u = (d % 3) * 24;
    p->v = (d / 3) * 32 + 0x40;
    addpDrawBackgroundImage(ot, p);
    p++;
    D_800EC410_game.prim = p;
}

// ---- Model animation ------------------------------------------------------

void Briefing_UpdateModels_801399DC(UpdateModelsItem *arr) {
    u8 m[8];
    s32 i;
    s32 dx, dy, dz;
    s32 n;
    s32 m1;
    Pair *tbl;
    UpdateModelsItem *p;
    s32 k;

    for (i = 0; i < 5; i++) {
        p = &arr[i];
        if (!(p->flags & 1)) {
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
            if (p->loopAnim != -1) {
                p->animFrame = tbl[p->loopAnim].start;
                p->anim = p->loopAnim;
            } else {
                p->animFrame--;
            }
        }

        Model_PoseBones_800157A0(p, 1);
        Model_ProjectVerts_80016A80(p);

        if (p->flags & 2) {
            if (D_800EC410_game.gameMode == 0x17) {
                continue;
            }

            if (D_8013B9D8_scriptCtl.pc == (u16 *)D_8013B090_script) {
                k = rsin(D_800EC410_game.frame << 4) / 80 + 0x96;
            } else {
                k = rsin(D_800EC410_game.frame << 4) / 50 + 0x8C;
            }

            Briefing_ClampVertsY_80139F18(1, p->model->vertCount, k);
            Model_Draw_80017CF4(D_800EC410_game.ot, &D_800EA120_vertWork, p);
            Briefing_ClampVertsY_80139F18(0, p->model->vertCount, k);
            Model_DrawWireframe_8001C938(D_800EC410_game.ot, &D_800EA120_vertWork, p);
            Briefing_CopySplitRow_80139E44(k);
        } else {
            Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, p);

            if (D_8013B9D8_scriptCtl.unk48 != 0) {
                RoomModel_Project_8001610C((*(u8 **)&D_800B4E24_roomModels) + 0x80, &D_800E9D40_boneMat1, &D_800E7DC0_projVerts);
                RoomModel_Draw_80017F1C(D_800EC410_game.ot, &D_800E7DC0_projVerts, (*(u8 **)&D_800B4E24_roomModels) + 0x80, 0);
            }
        }
    }
}

void Briefing_CopySplitRow_80139E44(s32 row) {
    s32 y;
    Game *g = &D_800EC410_game;
    u8 *p = g->prim;
    u32 *ot = g->ot;
    u32 *o;
    Rect rect;

    y = row;

    if (g->bufIdx != 0) {
        y += 0x100;
    }

    rect.x = 0x18;
    rect.y = y;
    rect.w = 0x80;
    rect.h = 1;
    SetDrawMove(p, &rect, 0x200, 0);
    o = &ot[0xFFE];
    addp(o, p);
    p += 24;
    rect.x = 0x200;
    rect.y = 0;
    SetDrawMove(p, &rect, 0x18, y);
    addp(ot, p);
    p += 24;
    g->prim = p;
}

void Briefing_ClampVertsY_80139F18(s32 mode, s32 count, s32 limit) {
    Vtx3 *src;
    Vtx3 *dst;
    s32 i;

    src = ((Vtx3 *)&D_800E7DC0_projVerts);
    dst = ((Vtx3 *)&D_800EA120_vertWork);

    switch (mode) {
    case 0:
        for (i = 0; i < count; i++) {
            dst[i].sx = src[i].sx;
            dst[i].sy = ((s16) src[i].sy < limit) ? limit : src[i].sy;
            dst[i].sz = src[i].sz;
        }
        break;
    case 1:
        for (i = 0; i < count; i++) {
            dst[i].sx = src[i].sx;
            dst[i].sy = (limit < (s16) src[i].sy) ? limit : src[i].sy;
            dst[i].sz = src[i].sz;
        }
        break;
    }
}

// ---- Wipes ----------------------------------------------------------------

void Briefing_DrawOpenWipe_80139FF0(s32 x, s32 y) {
    Poly *p = D_800EC410_game.prim;
    DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    Tag *ot;
    p->len = 9;
    p->code = 0x2D;
    p->x0 = 192;
    p->y0 = 128-y;
    p->x1 = 192+x;
    p->y1 = 128-y;
    p->x2 = 192;
    p->y2 = 128+y;
    p->x3 = 192+x;
    p->y3 = 128+y;
    p->tpage = D_8013B9D8_scriptCtl.wipeBuf ? 0x193 : 0x183;
    p->u0 = 0;
    p->v0 = 0;
    p->u1 = 192;
    p->v1 = 0;
    p->u2 = 0;
    p->v2 = 255;
    p->u3 = 192;
    p->v3 = 255;
    ot = &buf->ot[4095];
    addPrim24(ot, p);
    p++;
    p->len = 9;
    p->code = 0x2D;
    p->x0 = 192-x;
    p->y0 = 128-y;
    p->x1 = 192;
    p->y1 = 128-y;
    p->x2 = 192-x;
    p->y2 = 128+y;
    p->x3 = 192;
    p->y3 = 128+y;
    p->tpage = D_8013B9D8_scriptCtl.wipeBuf ? 0x190 : 0x180;
    p->u0 = 0;
    p->v0 = 0;
    p->u1 = 192;
    p->v1 = 0;
    p->u2 = 0;
    p->v2 = 255;
    p->u3 = 192;
    p->v3 = 255;
    addPrim24(ot, p);
    p++;
    D_800EC410_game.prim = p;
}

void Briefing_DrawCloseWipe_8013A144(s32 x, s32 y) {
    Poly *p = D_800EC410_game.prim;
    DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    Tag *ot;
    Tile *t;
    p->len = 9;
    p->code = 0x2D;
    p->x0 = 192-x;
    p->y0 = 128-y;
    p->x1 = 192;
    p->y1 = 128-y;
    p->x2 = 192-x;
    p->y2 = 128+y;
    p->x3 = 192;
    p->y3 = 128+y;
    p->tpage = D_8013B9D8_scriptCtl.wipeBuf ? 0x190 : 0x180;
    p->u0 = 0;
    p->v0 = 0;
    p->u1 = 192;
    p->v1 = 0;
    p->u2 = 0;
    p->v2 = 255;
    p->u3 = 192;
    p->v3 = 255;
    ot = &buf->ot[4095];
    addPrim24(ot, p);
    p++;
    p->len = 9;
    p->code = 0x2D;
    p->x0 = 192;
    p->y0 = 128-y;
    p->x1 = 192+x;
    p->y1 = 128-y;
    p->x2 = 192;
    p->y2 = 128+y;
    p->x3 = 192+x;
    p->y3 = 128+y;
    p->tpage = D_8013B9D8_scriptCtl.wipeBuf ? 0x193 : 0x183;
    p->u0 = 0;
    p->v0 = 0;
    p->u1 = 192;
    p->v1 = 0;
    p->u2 = 0;
    p->v2 = 255;
    p->u3 = 192;
    p->v3 = 255;
    addPrim24(ot, p);
    p++;
    t = (Tile *)p;
    *(u32 *)&t->r = 0;
    t->len = 3;
    t->code = 0x60;
    t->x = 0;
    t->y = 0;
    t->w = 0x180;
    t->h = 128-y;
    addPrim24(ot, t);
    p++;
    t = (Tile *)p;
    *(u32 *)&t->r = 0;
    t->len = 3;
    t->code = 0x60;
    t->x = 0;
    t->y = 128+y;
    t->w = 0x180;
    t->h = 128-y;
    addPrim24(ot, t);
    p++;
    t = (Tile *)p;
    *(u32 *)&t->r = 0;
    t->len = 3;
    t->code = 0x60;
    t->x = 0;
    t->y = 0;
    t->w = 192-x;
    t->h = 0x100;
    addPrim24(ot, t);
    p++;
    t = (Tile *)p;
    *(u32 *)&t->r = 0;
    t->len = 3;
    t->code = 0x60;
    t->x = 192+x;
    t->y = 0;
    t->w = 192-x;
    t->h = 0x100;
    addPrim24(ot, t);
    p++;
    D_800EC410_game.prim = p;
}

// ---- Text and scanlines ---------------------------------------------------

s32 Briefing_CenterTextX_8013A364(u8 *text) {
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

void Briefing_DrawScanlines_8013A3F4(void) {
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
    addpDrawIconRow(ot, p);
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
        addpDrawIconRow(ot, p);
        p += 0x78;
        p[3] = 1;
        *(u32 *)(p + 4) = 0xE1000240;
        addpDrawIconRow(ot, p);
        p += 0x30;
    }

    D_800EC410_game.prim = p;
    t = D_8013B720_jitterTimer;
    D_8013B720_jitterTimer = t - 1;

    if (t >= 11) {
        lim = 0;
        amp = 4;
    } else {
        lim = 10;
        amp = 4;

        if (t <= 0) {
            D_8013B720_jitterTimer = (u16)(rnd() % 200) + 20;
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
                addpDrawIconRow(ot, p);
                p += 0x18;
                r.x = 0;
                r.y = y;
                r.w = 0x180;
                r.h = 1;
                SetDrawMove(p, &r, 0, (yoff + 0xFF));
                addpDrawIconRow(ot, p);
                p += 0x18;
            }

            if (off > 0) {
                r.x = 0;
                r.y = (yoff + 0xFF);
                r.w = 0x180 - off;
                r.h = 1;
                SetDrawMove(p, &r, off, y);
                addpDrawIconRow(ot, p);
                p += 0x18;
                r.x = 0;
                r.y = y;
                r.w = 0x180;
                r.h = 1;
                SetDrawMove(p, &r, 0, (yoff + 0xFF));
                addpDrawIconRow(ot, p);
                p += 0x18;
            }
        }
    }

    D_800EC410_game.prim = p;
}

// ---- Swirl and tunnel -----------------------------------------------------

void Briefing_InitSwirlMesh_8013A82C(void) {
    MeshPoint *p;
    s32 i;
    s32 j;
    s32 ang;
    s32 base;
    s32 r;

    D_8013BA38_swirlMesh = (MeshPoint *)Mem_Smalloc_8008C17C(0x600);
    p = D_8013BA38_swirlMesh;
    base = 0;

    for (i = 0; i < 12; i++) {
        for (j = 0, ang = base; j < 16; j++) {
            r = (i * i * 300) / 144;
            p->x = ((rcos(ang) * r) >> 12) + 0xC0;
            p->y = ((rsin(ang) * r) >> 12) + 0x78;
            p->rgb = 0;
            ang += 0x100;
            p++;
        }

        base += 0x80;
    }
}

void Briefing_UpdateSwirlColors_8013A944(void) {
    Cell *p;
    Cell *c;
    Cell *l;
    Cell *r;
    s32 i;
    s32 x;
    s32 v;

    i = 12;
    p = (*(Cell **)&D_8013BA38_swirlMesh) + 0xB0;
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

    p = (*(Cell **)&D_8013BA38_swirlMesh);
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

void Briefing_DrawSwirl_8013AB40(void) {
    MESH_POLY_G4 *poly;
    MESH_POINT *src;
    MESH_POINT *next;
    u32 *ot;
    s32 i;
    s32 j;

    poly = D_800EC410_game.prim;
    src = (*(MESH_POINT **)&D_8013BA38_swirlMesh);
    ot = D_800EC410_game.ot + 0xFFF;
    Briefing_UpdateSwirlColors_8013A944();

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

void Briefing_DrawWireTunnel_8013AC58(void) {
    LINE_F2 *p;
    u32 *ot;
    SVECTOR v;
    SVECTOR w;
    s32 z;
    s32 r;
    s32 k;
    s32 cx, cy;

    p = D_800EC410_game.prim;
    ot = D_800EC410_game.ot + 0xFFF;
    SetRotMatrix(&D_800AF180_aspectMatrix);
    SetTransMatrix(&D_800AF180_aspectMatrix);

    for (z = ~(D_800EC410_game.frame * 24) & 0xFF; z < 0x1FFF; z += 0x100) {
        r = rsin(z >> 2);
        cx = (rcos(z >> 1) * r) >> 17;
        cy = (rsin(z >> 1) * r) >> 17;
        v.vx = (rcos(0) >> 4) + cx;
        v.vy = (rsin(0) >> 4) + cy;
        v.vz = z;
        gte_ldv0(&v);
        gte_rtps();

        for (k = 0x20; k < 0x1001; k += 0x20) {
            w.vx = (rcos(k) >> 4) + cx;
            w.vy = (rsin(k) >> 4) + cy;
            w.vz = z;
            gte_ldv0(&w);
            gte_rtps();
            *(u32 *)&p->r0 = 0x8000;
            p->len = 3;
            p->code = 0x40;
            gte_stsxy2(&p->xy1);
            gte_stsxy1(&p->xy0);
            addpIntroUpdate(ot, p);
            p++;
        }
    }

    (*(LINE_F2 **)&D_800EC414_gamePrim) = p;
}
