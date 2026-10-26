// ski.h: MINI1.EXE's game (src/minigames/ski_kidz_racing): the objects its functions share, besides the racers
// (include/skiracer.h). Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef SKI_H
#define SKI_H

#include "libgpu.h"
#include "sprt.h"

// A time: seconds and ticks, 1600 ticks per second (Ski_FormatTime_8010198C prints it, Ski_CompareTime_8011ED9C
// orders two). The race and lap clocks of a racer (SkiRacer.raceTime, lapSeconds / lapTicks) have the same layout.
typedef struct SkiTime {
    s16 seconds;            // 0x0
    s16 ticks;              // 0x2
} SkiTime;

// A banner of D_8013832C_bannerTable (the race messages and their art; Ski_ShowMessage_80101A6C sets one up).
typedef struct SkiBanner {
    u16 x;                  // 0x0 screen x
    u16 y;                  // 0x2 screen y
    u16 w;                  // 0x4 width
    u16 h;                  // 0x6 height
    u16 u;                  // 0x8 texture u
    u16 v;                  // 0xA texture v
    s16 tpage;              // 0xC texture page, for SetDrawMode
    u16 clut;               // 0xE CLUT
} SkiBanner;

// A sky backdrop (D_80177F00_skyPanels[4], one per view and buffer; Ski_InitSky_80119E10 builds them,
// Ski_DrawTerrain_8011C310 draws them).
typedef struct SkiSkyPanel {
    TILE t0;                // 0x00 sky gradient tile, top colour
    TILE t1;                // 0x10 copy of t0, bottom colour
    Sprt spr;               // 0x20 textured strip
    DR_MODE drawMode;       // 0x34 draw mode with a texture window
    DR_TWIN texWindow;      // 0x40
    POLY_FT4 ft[2];         // 0x4C
} SkiSkyPanel;

// A racer model (D_8016F798_modelHeaders[6]; Ski_InitModels_8010F10C loads them, Ski_DrawModel_8010F374 draws them):
// the vertex and face counts, the vertices, then the faces.
typedef struct SkiModel {
    s16 nverts;             // 0x0
    s16 nfaces;             // 0x2
    SVECTOR verts[1];       // 0x4
} SkiModel;

// A bone of a racer model (D_8016F7B0_modelBones[6]): its first vertex (the next bone's ends its run,
// Ski_DrawModel_8010F374) and its offset.
typedef struct SkiModelBone {
    s16 vertStart;          // 0x0
    s16 x;                  // 0x2
    s16 y;                  // 0x4
    s16 z;                  // 0x6
} SkiModelBone;

// A racer's render record (D_80173980_racerRender[5], 0x34 bytes): Ski_UpdateRacer_80112690 fills it from the racer
// each frame, Ski_DrawRacer_8011028C draws from it.
typedef struct SkiRacerRender {
    s32 x;                  // 0x00 racer x
    s32 z;                  // 0x04 racer z
    s32 y;                  // 0x08 racer y << 2
    s32 groundY;            // 0x0C terrain height under the racer (<< 2), bilinear from the height map; equal to y while
                            //      on the snow (runtime: evidence/exp-r15-K0-ski-render-copies.json.gz, 1,100 frames)
    s32 ySpringOffset;      // 0x10 racer ySpring - y (the spring-follower offset; same evidence, every frame)
    u16 heading;            // 0x14 racer heading >> 8
    s16 skiSpread;          // 0x16 racer skiSpread + 0x60 (same evidence)
    s16 angleSmooth0;       // 0x18 racer angleSmooth0 (wrapped to +-0x200)
    s16 angleSmooth1;       // 0x1A racer angleSmooth1 (wrapped to +-0x200)
    s16 angleAvg;           // 0x1C (angle0 + angle1) / 2
    u16 push0;              // 0x1E racer push0 scaled by 1 + (pushBoost & 0x7FFF) / 512 while pushBoost & 0x8000; in
                            //      split screen, a racer not in first place adds itself >> 4 (boost) or >> 2 (no boost)
    u16 push1;              // 0x20 racer push1, scaled the same way
    s16 flags;              // 0x22 copy of the racer's flags (same evidence)
    s16 groundSlope0;       // 0x24 copy of the racer's groundSlope0 (same evidence)
    s16 groundSlope1;       // 0x26 copy of the racer's groundSlope1
    s16 groundSlopeAcross;  // 0x28 copy of the racer's groundSlopeAcross
    s16 lateralVel;         // 0x2A copy of the racer's lateralVel
    s16 unk2C;
    s16 unk2E;
    u16 unk30;
    s16 pad32;
} SkiRacerRender;

// A racer's loop-sound voices (D_8016F258_loopSEVoices[], Ski_StartLoopSE_80112354): the handles of the two loop SEs
// it plays, mixed each frame by Ski_MixLoopSE_80112454.
typedef struct SkiLoopVoices {
    s16 voice0;             // 0x0 handle of loop SE 0x14
    s16 voice1;             // 0x2 handle of loop SE 0x15
} SkiLoopVoices;

// A gate line of the course (D_80140474_gates, D_80140470_gateCount of them): a point, a unit direction and a length.
// Ski_UpdateRacer_80112690 moves a racer's gate on as it crosses the next line.
typedef struct SkiGate {
    s16 x;                  // 0x0
    s16 z;                  // 0x2
    s16 dx;                 // 0x4
    s16 dz;                 // 0x6
    s16 len;                // 0x8
    s16 camIdx;             // 0xA low byte: the camera point for this gate (Ski_UpdateCamera_80117B94)
} SkiGate;

// A camera point of the course (D_801404A0_camPoints), picked by the racer's gate (Ski_UpdateCamera_80117B94).
typedef struct SkiCamPoint {
    s16 x;                  // 0x0
    s16 z;                  // 0x2
    s16 dx;                 // 0x4
    s16 dz;                 // 0x6
    s16 heights;            // 0x8 low byte: eye height above the terrain (<< 12); high byte: look-at height (mode 4,
                            //     (& 0xFF00) << 4)
    u16 flags;              // 0xA
} SkiCamPoint;

// A course node (D_801404A8_courseNodes, D_80140472_courseNodeCount of them), the CPU racers' route
// (Ski_CpuSetTargets_8010CD7C).
typedef struct SkiCourseNode {
    s16 x;                  // 0x0
    s16 z;                  // 0x2
    s16 w;                  // 0x4
    s16 d;                  // 0x6
    s16 next;               // 0x8
    s16 flags;              // 0xA
} SkiCourseNode;

// defined elsewhere; declared here for the prototypes below
struct PGT4;
struct Pose;
struct Prim;
struct SndBankHdr;

extern void Ski_RenderTextToVram_801011A0(Sprt *spr, s16 x, s16 y, u8 *str);
#ifndef DECLARES_Ski_DrawPropText_8010147C
extern void Ski_DrawPropText_8010147C(s16 x, s16 y, u8 *str, s16 clut);
#endif
extern u8 *Ski_FormatTime_8010198C(SkiTime *time);
extern void Ski_ShowMessage_80101A6C(s16 slot, u8 *msg, s16 time, s16 key);
extern void Ski_UpdateRanking_80104280(s32 unused);
#ifndef DECLARES_Ski_DrawCoursePreview_801051E8
extern struct PGT4 *Ski_DrawCoursePreview_801051E8(u32 *ot, SVECTOR *v, struct PGT4 *p, s16 tpage, s16 clut);
#endif
#ifndef DECLARES_Ski_CourseSelect_8010560C
extern s16 Ski_CourseSelect_8010560C(u16 flags);
#endif
#ifndef DECLARES_Ski_CharacterSelect_80107170
extern s16 Ski_CharacterSelect_80107170(s16 chr, u16 players);
#endif
extern void Ski_ShowRefPage_80109B60(s32 *pack, s16 page);
#ifndef DECLARES_Ski_PlayMenuBGM_8010A094
extern void Ski_PlayMenuBGM_8010A094(void);
#endif
#ifndef DECLARES_Ski_ShowBanner_8010A25C
extern void Ski_ShowBanner_8010A25C(s32 msg, s16 time, s16 prio);
#endif
#ifndef DECLARES_Ski_DrawTerrainLod2_8010AFD4
extern void Ski_DrawTerrainLod2_8010AFD4(s16 x, s16 y, s16 left, s16 right, s16 top, s16 bottom);
#endif
extern float Ski_CalcTurnPath_8010CA04(s32, s32, s32, s32, s32, s32, int, int, s32 *);
extern s16 Ski_DrawModel_8010F374(s16 n, s32 x, s32 y, s32 z, s32 ry, SVECTOR *pose, u32 *ot);
extern void Ski_DrawRacer_8011028C(SkiRacerRender *obj, s16 idx, SVECTOR (*hist)[4], u32 *work, s16 slot, struct Pose *pose);
#ifndef DECLARES_Ski_CollideObstacles_80116070
extern s16 Ski_CollideObstacles_80116070(s32 x, s32 z, s32 vx, s32 vz, s32 h, s16 *out);
#endif
#ifndef DECLARES_Ski_ResetModelPrims_80117240
extern void Ski_ResetModelPrims_80117240(s16 view);
#endif
extern void Ski_StopLoopVoices_801172AC(void);
#ifndef DECLARES_Ski_GetTerrainHeight_80117324
extern s32 Ski_GetTerrainHeight_80117324(s16 px, s16 pz);
#endif
extern void Ski_InitSky_80119E10(s32 unused);
#ifndef DECLARES_Ski_Atan2_8011DD7C
extern s16 Ski_Atan2_8011DD7C(s32 x, s32 y);
#endif
#ifndef DECLARES_Ski_LoadFile_8011E4E0
extern u8 *Ski_LoadFile_8011E4E0(char *name, u8 *dst);
#endif
extern u8 *Ski_Decompress_8011E748(u8 *src, u8 *dst);
#ifndef DECLARES_Ski_ClearFrameBuffers_8011EB8C
extern void Ski_ClearFrameBuffers_8011EB8C(void);
#endif
extern s32 Ski_LoadTim_8011EC00(u32 *p, s16 ix, s16 iy, s16 cx, s16 cy);
extern s16 Ski_CompareTime_8011ED9C(SkiTime *a, SkiTime *b);
#ifndef DECLARES_Ski_Sqrt_8011EECC
extern s32 Ski_Sqrt_8011EECC(s32 n);
#endif
#ifndef DECLARES_Ski_Rand_8011EF80
extern s16 Ski_Rand_8011EF80(void);
#endif
extern void *Ski_Alloc_8011F054(s32 size);
extern void Ski_Free_8011F0D4(void *ptr);
extern void Ski_FreeIfSet_8011F198(void *ptr);
#ifndef DECLARES_Ski_Fatal_8011F598
extern void Ski_Fatal_8011F598(s32 name);
#endif
extern void Ski_VSyncCallback_8011FDFC(void);
extern void Ski_DrawWipe_80121A58(s32 ot, struct Prim *p, s16 step);
#ifndef DECLARES_Ski_ResetRecords_8012353C
extern void Ski_ResetRecords_8012353C(void);
#endif

// src/minigames/ski_kidz_racing/sound/snd.c
extern s16 Snd_OpenBank_80133230(s32 src, struct SndBankHdr *hdr, u32 spu);
#ifndef DECLARES_Snd_CloseSeq_80133714
extern s16 Snd_CloseSeq_80133714(s16 seq);
#endif
#ifndef DECLARES_Snd_SetSeqVolume_80133C00
extern s16 Snd_SetSeqVolume_80133C00(s16 seq, s16 vol);
#endif
#ifndef DECLARES_Snd_PlaySEEx_8013497C
extern s16 Snd_PlaySEEx_8013497C(u8 bank, u8 prog, u8 key, s16 volL, s16 volR, s16 pitch);
#endif
extern void Sound_StopAllSE_80134BE0(s32 clear);

#endif // SKI_H
