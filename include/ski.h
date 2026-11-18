// ski.h: MINI1.EXE's game (src/minigames/ski_kidz_racing): the objects its functions share, besides the racers
// (include/skiracer.h). Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef SKI_H
#define SKI_H

#include "libgpu.h"
#include "sprt.h"

#include "minigame_heap.h"
#include "minigame_pad.h"
#include "pad.h"
#include "skiracer.h"

// Types other files define, for the prototypes below.
struct Block;
struct Panic;

// Types other files define, for the prototypes below.
struct SkiRacer;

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
    SPRT spr;               // 0x20 textured strip
    DR_MODE drawMode;       // 0x34 draw mode with a texture window
    DR_TWIN texWindow;      // 0x40
    POLY_FT4 ft[2];         // 0x4C
} SkiSkyPanel;

// A racer model (D_8016F798_modelHeaders[6]; Ski_InitModels_8010F10C points them into D_801403C0_models, Ski_DrawModel_8010F374 draws them):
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
                            //      on the snow (seen in game)
    s32 ySpringOffset;      // 0x10 racer ySpring - y (the spring-follower offset; seen in game, every frame)
    u16 heading;            // 0x14 racer heading >> 8
    s16 skiSpread;          // 0x16 racer skiSpread + 0x60 (seen in game)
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
    u16 flags;              // 0xA low nibble: the camera mode of a title-demo or replay view
                            //     (SKI_CAMPOINT_MODE_MASK)
} SkiCamPoint;

// The camera mode Ski_UpdateCamera_80117B94 switches on (kept in D_8014048C_camMode), named from the code, its one
// reader. In the title demo and replays it is the low nibble of the racer's gate's camera point; in a race it is
// SKI_CAM_CHASE, or SKI_CAM_CHASE_FRONT while L1 and R1 are held; SKI_CAM_OVERHEAD comes from raceFlags. Seen in RAM in
// the title demo of all three courses, run from the title with no input (the courses loaded one after another by the
// game; the title reached from a saved time trial by menu presses, with the emulator's port-1 pad set to an analog pad,
// as MINI1 read no press from the digital one): the mode read 0-4 and 9 in the first course's demo, 0-3 and 6 in the
// second's, 0-3, 6 and 9 in the third's, and RAM printouts of each course's camera points held those modes and no
// others. Mode 5 is handled as CHASE_FRONT is (no course point uses it) and stays a number. In split screen
// Ski_UpdateChaseCamera_801175C8 keeps its own 0 / 1 per player (1 while L1 and R1 are held) in this variable and the
// s16 after it, not these values.
#define SKI_CAMPOINT_MODE_MASK 0xF
#define SKI_CAM_FIXED 0         // eye at the camera point (its height above the terrain from the point), looking at
                                // the racer
#define SKI_CAM_HALFWAY 1       // eye halfway from the point to the racer, kept 0x10000 or more above the terrain
                                // (y grows down)
#define SKI_CAM_PULLED_BACK 2   // eye moved from the point away from the racer by half the point-to-racer offset,
                                // the same terrain limit
#define SKI_CAM_FIXED_ZOOM 3    // as SKI_CAM_FIXED, with the projection distance (zoom) growing with the eye-to-racer
                                // distance, 0x1C0-0x1000
#define SKI_CAM_FIXED_AIM 4     // eye at the point looking along its direction at a set height, the zoom growing as
                                // the racer moves along that direction
#define SKI_CAM_FIXED_NARROW 6  // as SKI_CAM_FIXED with projection distance 0x800, against the chase's 0x1C0; seen in
                                // game as a close view of one racer
#define SKI_CAM_OVERHEAD 7      // eye straight above the racer, projection distance 0x140; only in a replay outside
                                // Match Race with raceFlags bit 0x800 set (R1 toggles it in a replay, from the code;
                                // not seen)
#define SKI_CAM_CHASE 8         // along the racer's heading at distance 0x200, more while the start countdown is above
                                // 120; seen in game as Spike from behind in a time trial
#define SKI_CAM_CHASE_FRONT 9   // the chase turned half a circle (SKI_CAM_FRONT_BIT), its distance from the point's
                                // values; seen in game as a racer facing the camera in the title demo
// Bit 0 of a chase-branch mode (5, 8, 9): set, the view's heading is turned half a circle (from the code).
#define SKI_CAM_FRONT_BIT 1

// A course node (D_801404A8_courseNodes, D_80140472_courseNodeCount of them), the CPU racers' route
// (Ski_CpuSetTargets_8010CD7C).
typedef struct SkiCourseNode {
    s16 x;                  // 0x0
    s16 z;                  // 0x2
    s16 w;                  // 0x4
    s16 d;                  // 0x6
    s16 next;               // 0x8
    s16 flags;              // 0xA SKI_NODE_KIND_MASK / SKI_NODE_INDEX_MASK
} SkiCourseNode;

// SkiCourseNode.flags, from the code: Ski_CpuSetTargets_8010CD7C sends a grounded CPU racer that hit a wall from a
// node whose kind is SKI_NODE_LINK to the node in its low 12 bits, and Ski_InitRacers_80111CC4 never starts a
// time-trial rival on such a node. In RAM printouts of each course's nodes during the title demo, the third course's
// nodes 43 and 44 (of 93) read 0x105D and 0x100F; the first two courses have no node with flags set. No racer was
// watched taking a link.
#define SKI_NODE_KIND_MASK 0xF000
#define SKI_NODE_LINK 0x1000
#define SKI_NODE_INDEX_MASK 0xFFF

// defined elsewhere; declared here for the prototypes below
struct PGT4;
struct Pose;
struct Prim;
struct SndBankHdr;

extern void Ski_RenderTextToVram_801011A0(SPRT *spr, s16 x, s16 y, u8 *str);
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
extern void Snd_Tick_8012D298(void);
extern void Snd_Init_80132B98(void);
extern void Snd_Shutdown_80132EC4(void);
extern s16 Snd_IsDmaBusy_801333D8(void);
extern s32 Snd_CloseBank_801333FC(s16 bank);
extern s16 Snd_OpenSeq_801334E0(s16 id, u8 *data);
extern s16 Snd_SetSEVoiceLimit_80133764(s16 limit);
extern void Snd_SetReverbType_80133808(s16 type);
extern void Snd_SetReverbDepth_801338CC(s16 depthL, s16 depthR);
extern void Snd_SetReverbDelay_8013395C(short value);
extern void Snd_SetReverbFeedback_80133A04(short value);
extern void Snd_SetMono_80133A6C(s16 on);
extern void Snd_SetTickRate_80133A78(s16 mode);
extern void Snd_SetMasterVolume_80133BB8(s32 left, s32 right);
extern s16 Snd_SetBankSEVolume_80133E20(s16 id, s16 vol);
extern void Snd_PlaySeq_801342A0(s16 seq);
extern void Snd_StopOrPauseSeq_80134340(s16 seq, s16 mode);
extern void Snd_StopSE_80134A60(s16 seq);
extern void Snd_SetSEVolScale_80134D18(s16 seq, s16 volL, s16 volR);
extern void Snd_SetSEPitchScale_80134DA4(s16 seq, s32 scale);

// src/minigames/ski_kidz_racing/game/Ski_ScrambleSeed_8011F004.c
extern s16 Ski_ScrambleSeed_8011F004(s16 seed);

// src/minigames/ski_kidz_racing/system/Gcc_main_80101198.c
extern void Gcc_main_80101198(void);

// src/minigames/ski_kidz_racing/game/Ski_InitCd_8011F170.c
extern void Ski_InitCd_8011F170(void);

// src/minigames/ski_kidz_racing/game/Ski_StopAllSE_8011F424.c
extern void Ski_StopAllSE_8011F424(void);

// src/minigames/ski_kidz_racing/game/Ski_StopLoopSE_8011F444.c
extern void Ski_StopLoopSE_8011F444(void);

// src/minigames/ski_kidz_racing/game/Ski_AddRumbleLarge_80123688.c
extern void Ski_AddRumbleLarge_80123688(s32 idx, s16 val);

// src/minigames/ski_kidz_racing/game/Ski_ClearVram_8011EB08.c
extern void Ski_ClearVram_8011EB08(void);

// src/minigames/ski_kidz_racing/game/Ski_CompareRacers_80101F3C.c
extern s16 Ski_CompareRacers_80101F3C(struct SkiRacer *a, struct SkiRacer *b);

// src/minigames/ski_kidz_racing/game/Ski_Dist2D_8011EDE0.c
extern s32 Ski_Dist2D_8011EDE0(s32 x, s32 y);

// src/minigames/ski_kidz_racing/game/Ski_ResetRankChange_8010A294.c
extern void Ski_ResetRankChange_8010A294(void);

// src/minigames/ski_kidz_racing/game/Ski_SeedRand_8011EF70.c
extern void Ski_SeedRand_8011EF70(void);

// src/minigames/ski_kidz_racing/game/Ski_AddRumbleSmall_801236C8.c
extern void Ski_AddRumbleSmall_801236C8(s32 idx, s16 val);

// src/minigames/ski_kidz_racing/game/Ski_ApplySoundMode_8011F464.c
extern void Ski_ApplySoundMode_8011F464(void);

// src/minigames/ski_kidz_racing/game/Ski_FadeOutBGM_8011F490.c
extern void Ski_FadeOutBGM_8011F490(s16 frames);

// src/minigames/ski_kidz_racing/game/Ski_InitTimeDigitTables_801017A0.c
extern void Ski_InitTimeDigitTables_801017A0(void);

// src/minigames/ski_kidz_racing/game/Ski_PlayCourseBGM_8011F688.c
extern void Ski_PlayCourseBGM_8011F688(void);

// src/minigames/ski_kidz_racing/game/Ski_ResetTextCounts_80109F58.c
extern void Ski_ResetTextCounts_80109F58(void);

// src/minigames/ski_kidz_racing/game/Ski_ResetRacer_80111B78.c
extern void Ski_ResetRacer_80111B78(struct SkiRacer *o, s16 id);

// src/minigames/ski_kidz_racing/game/Ski_StepCpuThinkSlot_8010ED98.c
extern void Ski_StepCpuThinkSlot_8010ED98(void);

// src/minigames/ski_kidz_racing/game/Ski_Free_8011F244.c
extern void Ski_Free_8011F244(void *ptr);

// src/minigames/ski_kidz_racing/game/Ski_InitCpuThinkOrder_8010E91C.c
extern void Ski_InitCpuThinkOrder_8010E91C(void);

// src/minigames/ski_kidz_racing/game/Ski_PlayRacerSE_8010EE00.c
extern void Ski_PlayRacerSE_8010EE00(struct SkiRacer *o, s16 se);

// src/minigames/ski_kidz_racing/game/Ski_ReadPadButtons_80123710.c
extern s32 Ski_ReadPadButtons_80123710(s32 idx);

// src/minigames/ski_kidz_racing/game/Ski_ResetBGM_8011F4E4.c
extern void Ski_ResetBGM_8011F4E4(void);

// src/minigames/ski_kidz_racing/game/Ski_StepBGMFade_8011F500.c
extern void Ski_StepBGMFade_8011F500(void);

// src/minigames/ski_kidz_racing/game/Ski_SetupGrid_80123314.c
extern void Ski_SetupGrid_80123314(void);

// src/minigames/ski_kidz_racing/game/Ski_SkipCountdown_80123660.c
extern void Ski_SkipCountdown_80123660(void);

// src/minigames/ski_kidz_racing/game/Ski_AssignLoopSounds_80112214.c
extern void Ski_AssignLoopSounds_80112214(void);

// src/minigames/ski_kidz_racing/game/Ski_InitStickDeadzone_8011E064.c
extern void Ski_InitStickDeadzone_8011E064(s16 a, s16 b);

// src/minigames/ski_kidz_racing/game/Ski_StartLoopSE_80112354.c
extern void Ski_StartLoopSE_80112354(void);

// src/minigames/ski_kidz_racing/game/Ski_ApplyStickDeadzone_8011E304.c
extern void Ski_ApplyStickDeadzone_8011E304(s16 x, s16 y);

// src/minigames/ski_kidz_racing/game/Ski_DrawMenuBackground_80105118.c
extern void Ski_DrawMenuBackground_80105118(void);

// src/minigames/ski_kidz_racing/game/Ski_DrawText_80109F68.c
extern void Ski_DrawText_80109F68(s16 x, s16 y, u8 *str, s16 clut);

// src/minigames/ski_kidz_racing/game/Ski_MixLoopSE_80112454.c
extern void Ski_MixLoopSE_80112454(void);

// src/minigames/ski_kidz_racing/game/Ski_CpuSteer_8010EA44.c
extern void Ski_CpuSteer_8010EA44(struct SkiRacer *c, s16 racer);

// src/minigames/ski_kidz_racing/game/Ski_ResetOTs_80123760.c
extern void Ski_ResetOTs_80123760(void);

// src/minigames/ski_kidz_racing/game/Ski_PlaySE_8011F2E0.c
extern s16 Ski_PlaySE_8011F2E0(s16 idx);

// src/minigames/ski_kidz_racing/game/Ski_StepMessages_80102624.c
extern void Ski_StepMessages_80102624(s16 active);

// src/minigames/ski_kidz_racing/game/Ski_UpdateRacers_80115C48.c
extern void Ski_UpdateRacers_80115C48(void);

// src/minigames/ski_kidz_racing/game/Ski_PlaySEPan_8011F358.c
extern s16 Ski_PlaySEPan_8011F358(s16 idx, s16 x, s16 y, s16 z);

// src/minigames/ski_kidz_racing/game/Ski_CollideRacers_801167E8.c
extern void Ski_CollideRacers_801167E8(void);

// src/minigames/ski_kidz_racing/game/Ski_UpdateRumble_8011F6B0.c
extern void Ski_UpdateRumble_8011F6B0(void);

// src/minigames/ski_kidz_racing/game/Ski_DrawTitleSprite_8010A2A0.c
extern void Ski_DrawTitleSprite_8010A2A0(void);

// src/minigames/ski_kidz_racing/game/Ski_InitHeap_8011F5C8.c
extern void Ski_InitHeap_8011F5C8(void);

// src/minigames/ski_kidz_racing/game/Ski_InitModels_8010F10C.c
extern void Ski_InitModels_8010F10C(void);

// src/minigames/ski_kidz_racing/game/Ski_InitTextSprites_801012E8.c
extern void Ski_InitTextSprites_801012E8(void);

// src/minigames/ski_kidz_racing/game/Ski_PlayPlayerSE_8011E8FC.c
extern void Ski_PlayPlayerSE_8011E8FC(s16 idx, s16 se);

// src/minigames/ski_kidz_racing/game/Ski_InitCameras_80117480.c
extern void Ski_InitCameras_80117480(void);

// src/minigames/ski_kidz_racing/game/Ski_InitTitleSprite_80104B64.c
extern void Ski_InitTitleSprite_80104B64(void);

// src/minigames/ski_kidz_racing/game/Ski_UpdatePads_8011F930.c
extern void Ski_UpdatePads_8011F930(void);

// src/minigames/ski_kidz_racing/game/Ski_RollRivalTimes_80122FD0.c
extern void Ski_RollRivalTimes_80122FD0(void);

// src/minigames/ski_kidz_racing/game/Ski_CpuSetTargets_8010CD7C.c
extern void Ski_CpuSetTargets_8010CD7C(struct SkiRacer *k, s16 type);

// src/minigames/ski_kidz_racing/game/Ski_InitMenuBackground_80104C60.c
extern void Ski_InitMenuBackground_80104C60(s16 theme);

// src/minigames/ski_kidz_racing/game/Ski_RefPagesScreen_80109DA0.c
extern void Ski_RefPagesScreen_80109DA0(void);

// src/minigames/ski_kidz_racing/game/Ski_UpdateChaseCamera_801175C8.c
extern void Ski_UpdateChaseCamera_801175C8(s16 flag, s16 id);

// src/minigames/ski_kidz_racing/game/Ski_LoadCourse_8011FF38.c
extern void Ski_LoadCourse_8011FF38(s16 course, s16 alt);

// src/minigames/ski_kidz_racing/game/Ski_DrawRacers_80115D3C.c
extern void Ski_DrawRacers_80115D3C(s32 unused, s16 view);

// src/minigames/ski_kidz_racing/game/Ski_InitRacers_80111CC4.c
extern void Ski_InitRacers_80111CC4(void);

// src/minigames/ski_kidz_racing/game/Ski_StartFrame_8011FADC.c
extern void Ski_StartFrame_8011FADC(s16 stick);

// src/minigames/ski_kidz_racing/game/Ski_PlayBGM_8011E9FC.c
extern void Ski_PlayBGM_8011E9FC(s16 bgm);

// src/minigames/ski_kidz_racing/game/Ski_RunMode_80121244.c
extern s16 Ski_RunMode_80121244(s16 mode);

// src/minigames/ski_kidz_racing/game/Ski_DrawTerrainLod1_8010BBA8.c
extern void Ski_DrawTerrainLod1_8010BBA8(s16 x, s16 y);

// src/minigames/ski_kidz_racing/game/Ski_DrawTerrainLod4_8010C6D0.c
extern void Ski_DrawTerrainLod4_8010C6D0(s16 x, s16 y);

// src/minigames/ski_kidz_racing/game/Ski_DrawTerrain_8011C310.c
extern void Ski_DrawTerrain_8011C310(s32 unused, s16 view);

// src/minigames/ski_kidz_racing/game/Ski_BuildTerrain_80119268.c
extern void Ski_BuildTerrain_80119268(u8 *data, s32 unused, s16 flag);

// src/minigames/ski_kidz_racing/game/Ski_InitRaceHud_80102018.c
extern void Ski_InitRaceHud_80102018(void);

// src/minigames/ski_kidz_racing/game/Ski_DrawTerrainLod3_8010BFC0.c
extern void Ski_DrawTerrainLod3_8010BFC0(s16 x, s16 y, s16 left, s16 right, s16 top, s16 bottom);

// src/minigames/ski_kidz_racing/game/Ski_InitCourseData_8011A034.c
extern void Ski_InitCourseData_8011A034(s16 idx);

// src/minigames/ski_kidz_racing/game/Ski_DrawHud2P_80103A88.c
extern void Ski_DrawHud2P_80103A88(s16 active);

// src/minigames/ski_kidz_racing/game/Ski_DrawTerrainLod0_8010A3F8.c
extern void Ski_DrawTerrainLod0_8010A3F8(s16 x, s16 y, s16 left, s16 right, s16 top, s16 bottom);

// src/minigames/ski_kidz_racing/game/Ski_UpdateRacer_80112690.c
extern void Ski_UpdateRacer_80112690(struct SkiRacer *o, s16 id);

// src/minigames/ski_kidz_racing/game/Ski_UpdateCamera_80117B94.c
extern void Ski_UpdateCamera_80117B94(s32 active);

// src/minigames/ski_kidz_racing/game/Ski_DrawHud_801028BC.c
extern void Ski_DrawHud_801028BC(s16 active);

// src/minigames/ski_kidz_racing/game/Ski_RaceLoop_80121BD8.c
extern s16 Ski_RaceLoop_80121BD8(u16 mode);

// src/minigames/ski_kidz_racing/game/Ski_DrawCellShape_8011A454.c
extern void Ski_DrawCellShape_8011A454(s32 x, s32 z);

// src/minigames/ski_kidz_racing/game/Ski_HubMenu_801085E4.c
extern s16 Ski_HubMenu_801085E4(u16 sel, s16 mode);

// Globals other files use too. One defined in C is defined in the file that owns it; the rest live in the image's disassembly.
extern char D_80100334_errFmt[];
extern CdPath D_80100340_cdPrefix[1];
#ifndef DECLARES_D_80137F24_propGlyphs
extern u8 D_80137F24_propGlyphs[];
#endif
#ifndef DECLARES_D_80138024_propGlyphsExt
extern u8 D_80138024_propGlyphsExt[];
#endif
extern SkiBanner D_8013832C_bannerTable[];
extern u16 D_801384B4_menuScrollCurve[];
extern u16 D_80138658_modelBoneLists[];
extern s16 D_8013906C_sinTable[];
extern u16 D_8013986C_seTable[];
extern s16 D_80139A94_rivalTypes[][5];
extern s16 D_80139AB4_rivalTypesUnlocked[];
extern u8 D_80140268_strSpeedFmt[];
extern u8 D_80140270_strLapCountFmt[];
extern u32 *D_80140340_curOt2;
extern s16 D_80140344_textTpage;
extern s16 D_80140346_curLap;
#ifndef DECLARES_D_80140348_replayOt2Buf
extern u8 *D_80140348_replayOt2Buf;
#endif
#ifndef DECLARES_D_8014034C_speedKmh
extern s16 D_8014034C_speedKmh;
#endif
#ifndef DECLARES_D_80140354_hubMenuPack
extern s32 *D_80140354_hubMenuPack;
#endif
extern s32 D_80140358_camX;
extern s32 D_8014035C_camY;
extern s32 D_80140360_camZ;
extern s16 D_80140364_activePad;
extern s16 D_80140366_textClut;
#ifndef DECLARES_D_80140368_camPitch
extern s32 D_80140368_camPitch;
#endif
extern s16 D_80140370_seBank;
extern s16 D_80140372_bgmSeq;
extern s16 D_80140376_bgmIndex;
extern s16 D_80140378_racerCount;
extern s16 D_8014037A_bgmBank;
#ifndef DECLARES_D_8014037C_charSelectPack
extern s32 *D_8014037C_charSelectPack;
#endif
#ifndef DECLARES_D_80140380_player1Char
extern s16 D_80140380_player1Char;
#endif
#ifndef DECLARES_D_80140384_lastLapTime
extern SkiTime D_80140384_lastLapTime;
#endif
extern u32 *D_80140388_terrainPrims;
#ifndef DECLARES_D_8014038C_courseSelectPack
extern s32 *D_8014038C_courseSelectPack;
#endif
#ifndef DECLARES_D_80140390_courseMapH
extern s16 D_80140390_courseMapH;
#endif
extern s32 D_80140394_padHeld;
extern s32 D_80140398_terrainPrimIdx;
#ifndef DECLARES_D_8014039C_courseMapW
extern s16 D_8014039C_courseMapW;
#endif
#ifndef DECLARES_D_8014039E_geomScreen
extern s16 D_8014039E_geomScreen;
#endif
#ifndef DECLARES_D_801403A0_player2Char
extern s16 D_801403A0_player2Char;
#endif
extern u32 *D_801403A4_curOt;
#ifndef DECLARES_D_801403A8_pad1Held
extern s32 D_801403A8_pad1Held;
#endif
extern s16 D_801403AC_loopSoundCount;
#ifndef DECLARES_D_801403B0_pad2Held
extern s32 D_801403B0_pad2Held;
#endif
extern s16 D_801403B4_rankChangeTimer;
#ifndef DECLARES_D_801403B6_sameCharMode
extern s16 D_801403B6_sameCharMode;
#endif
extern s16 D_801403B8_lapCount;
#ifndef DECLARES_D_801403BA_courseMapCenterX
extern s16 D_801403BA_courseMapCenterX;
#endif
#ifndef DECLARES_D_801403BC_courseMapCenterY
extern s16 D_801403BC_courseMapCenterY;
#endif
extern s16 D_801403BE_sessionSeed;
#ifndef DECLARES_D_801403C0_models
extern s32 D_801403C0_models;
#endif
extern s16 D_801403C4_stickX;
extern s16 D_801403C6_stickY;
extern s32 D_801403C8_camHeight;
extern s32 D_801403CC_camDist;
extern s16 D_801403D0_bufIdx;
extern s16 D_801403D4_timClut;
extern s16 D_801403D6_replayLength;
extern s16 D_801403D8_textGlyphCount;
extern s16 D_801403DA_timImageH;
extern s16 D_801403E2_raceFrame;
extern s16 D_801403E4_replayFrame;
extern s16 D_801403E6_timTpage;
extern s16 D_801403E8_timImageW;
extern s16 D_801403F0_leftStickX[2];
extern s16 D_801403F4_leftStickY[2];
extern u16 D_801403F8_raceFlags;
extern u32 *D_801403FC_terrainPrimBufs;
extern u16 D_80140400_viewHeight;
extern s16 D_80140404_rightStickX[2];
#ifndef DECLARES_D_80140408_rightStickY
extern s16 D_80140408_rightStickY;
#endif
extern s16 D_8014040A_rightStickYP2;
#ifndef DECLARES_D_8014040C_options
extern u16 D_8014040C_options;
#endif
extern s16 D_8014040E_propTextCount;
#ifndef DECLARES_D_80140410_viewWidth
extern s16 D_80140410_viewWidth;
#endif
extern s16 D_80140412_geomOffsetX;
extern s16 D_80140414_geomOffsetY;
#ifndef DECLARES_D_80140418_ot2Bufs
extern u32 *D_80140418_ot2Bufs;
#endif
extern u32 *D_8014041C_ot2Buf1;
extern s16 D_80140420_bgmFadeStep;
extern s16 D_80140428_lapFlash[4];
#ifndef DECLARES_D_80140430_bgmVolume
extern s16 D_80140430_bgmVolume;
#endif
extern s32 D_80140434_padPressed;
extern s16 D_80140438_frameCount;
#ifndef DECLARES_D_8014043A_course
extern s16 D_8014043A_course;
#endif
#ifndef DECLARES_D_8014043C_sndTables
extern s32 *D_8014043C_sndTables;
#endif
#ifndef DECLARES_D_80140440_courseData
extern u8 *D_80140440_courseData;
#endif
#ifndef DECLARES_D_80140448_camHeading
extern s32 D_80140448_camHeading[2];
#endif
extern s32 D_80140450_pad1Pressed;
extern s32 D_80140454_pad2Pressed;
extern s16 D_80140458_cpuLookaheadBonus;
extern s16 D_8014045A_cpuThinkSlot;
extern s16 D_80140460_modelPrimWords;
extern u8 *D_80140464_modelPrimCursor;
extern s32 D_80140468_modelViewX;
extern s32 D_8014046C_modelViewZ;
#ifndef DECLARES_D_80140470_gateCount
extern u16 D_80140470_gateCount;
#endif
#ifndef DECLARES_D_80140472_courseNodeCount
extern u16 D_80140472_courseNodeCount;
#endif
#ifndef DECLARES_D_80140474_gates
extern SkiGate *D_80140474_gates;
#endif
#ifndef DECLARES_D_80140478_startLineX
extern s16 D_80140478_startLineX;
#endif
#ifndef DECLARES_D_8014047A_startLineZ
extern s16 D_8014047A_startLineZ;
#endif
extern s32 *D_8014047C_cellIndex;
extern s16 *D_80140480_cellShapes;
#ifndef DECLARES_D_80140484_startLineDX
extern s16 D_80140484_startLineDX;
#endif
#ifndef DECLARES_D_80140486_startLineDZ
extern s16 D_80140486_startLineDZ;
#endif
#ifndef DECLARES_D_8014048C_camMode
extern s16 D_8014048C_camMode;
#endif
#ifndef DECLARES_D_80140490_camRacer
extern s16 D_80140490_camRacer;
#endif
extern s16 D_8014049E_camCutCount;
extern SkiCamPoint *D_801404A0_camPoints;
#ifndef DECLARES_D_801404A4_courseNodeTotal
extern u16 D_801404A4_courseNodeTotal;
#endif
#ifndef DECLARES_D_801404A8_courseNodes
extern SkiCourseNode *D_801404A8_courseNodes __attribute__((section(".data")));
#endif
extern s32 D_801404B0_lastFileSize;
extern s16 D_801404B4_deadzoneInner;
extern struct Block *D_801404B8_heapHead;
extern u8 *D_801404BC_heapEnd;
#ifndef DECLARES_D_801404C0_heapHigh
extern u8 *D_801404C0_heapHigh;
#endif
extern s16 D_801404C8_randSeed;
#ifndef DECLARES_D_801404D0_courseRanks
extern s16 D_801404D0_courseRanks[3];
#endif
#ifndef DECLARES_D_801404D8_fastestLapHolders
extern s16 D_801404D8_fastestLapHolders[3];
#endif
#ifndef DECLARES_D_801404DE_hasReplay
extern s16 D_801404DE_hasReplay;
#endif
extern volatile u16 D_801404E4_vsyncCount;
#ifndef DECLARES_D_801404E8_record2Holders
extern s16 D_801404E8_record2Holders[3];
#endif
#ifndef DECLARES_D_801404F0_rumbleSmall
extern s16 D_801404F0_rumbleSmall;
#endif
extern s16 D_801404F2_rumbleSmallP2;
#ifndef DECLARES_D_801404F4_rumbleLarge
extern s16 D_801404F4_rumbleLarge[2];
#endif
extern s16 D_801404F6_rumbleLargeP2;
extern s16 D_801404F8_padState[2];
#ifndef DECLARES_D_801404FC_recordTimeHolders
extern s16 D_801404FC_recordTimeHolders[3];
#endif
extern volatile u16 D_80140502_vsyncFlags;
extern s16 D_80140508_loadedCourse;
#ifndef DECLARES_D_8014050A_countdown
extern s16 D_8014050A_countdown;
#endif
#ifndef DECLARES_D_8014050C_courseLaps
extern s16 D_8014050C_courseLaps __attribute__((section(".data")));
#endif
extern DR_MODE D_80140518_bannerDrawMode[];
extern s16 D_80140530_terrainBlockAvg[32][32];
extern SPRT_8 D_80140D30_textGlyphs[2][0x80];
extern SPRT D_80141D30_bannerSprites[2];
extern SPRT D_80141D58_courseMapSprites[2];
extern SkiLoopSound D_80141D80_loopSounds[];
extern TILE D_80141E10_menuBgEdgeTiles[2];
extern SkiRacer D_80141E30_racers[];
extern DR_MODE D_801420B0_textDrawModesCopy[2];
extern SPRT D_801420C8_propTextSprites[2][0x40];
extern SPRT D_80142AC8_fastestLapLabelSprites[2];
extern SPRT D_80142AF0_lapTimeLabelSprites[2];
extern SkiTime D_80142B18_lapTimes[4];
extern TILE D_80142B28_courseMapDots[2][5];
extern DrMode D_80142BC8_titleDrawModes[2];
extern SPRT D_80142BE0_titleSprites[2];
extern MATRIX D_80142C08_viewMatrix;
#ifndef DECLARES_D_80142C28_otBufs
extern u32 D_80142C28_otBufs[];
#endif
extern DR_MODE D_80144E28_courseMapDrawModes[2];
extern MATRIX D_80144E40_modelViewTrans;
extern s16 D_80144E60_messageX[8];
extern s16 D_80144E70_messageY[8];
extern SkiTime D_80144E80_prevRacerTimes[];
extern u32 D_80144E98_modelOts[][2][0x40];
extern SPRT D_80145898_totalTimeLabelSprites[2];
extern u8 D_801458C0_terrainShades[256][256];
#ifndef DECLARES_D_801558D0_rankSprites
extern SPRT D_801558D0_rankSprites[];
#endif
extern u8 *D_80155920_messageText[8];
#ifndef DECLARES_D_80155940_terrainFogColors
extern u32 D_80155940_terrainFogColors[][64];
#endif
extern u32 D_80159940_terrainFogRow64[];
extern SPRT D_8015D940_rankIconSprites[5][2];
extern s16 D_8015DA08_messageTimers[8];
extern u16 D_8015DA18_secondsDigits[0x3E8]; // 1000 entries
extern u16 D_8015E1E8_ticksDigits[0x640]; // 1600 entries
extern SPRT D_8015EE68_menuBgSprites[2][24];
extern DR_MODE D_8015F228_textDrawModes[2];
#ifndef DECLARES_D_8015F240_heightMap
extern s8 D_8015F240_heightMap[256][256];
#endif
extern DR_MODE D_8016F240_menuBgDrawModes[2];
extern SkiLoopVoices D_8016F258_loopSEVoices[4];
extern TILE D_8016F268_menuBgPanelTiles[2];
extern s16 D_8016F288_cpuThinkOrder[];
extern SkiModel *D_8016F798_modelHeaders[6];
extern SkiModelBone *D_8016F7B0_modelBones[6];
extern u8 D_8016F980_modelPrimBufs[];
extern SkiRacerRender D_80173980_racerRender[];
extern s32 D_80173A88_modelBoneOrigins[6][32];
extern void *D_80173D88_racerPoses[];
#ifndef DECLARES_D_80173DA0_crossVec
extern VECTOR D_80173DA0_crossVec;
#endif
#ifndef DECLARES_D_80173DB0_crossNormal
extern VECTOR D_80173DB0_crossNormal;
#endif
extern s16 D_80173DC0_gridAngle[];
extern s16 D_80173DD0_gridX[];
extern s16 D_80173DE0_gridY[];
extern s16 D_80173DF0_gridZ[];
extern u8 D_80177E00_cellShadeColors[64][4];
extern SkiSkyPanel D_80177F00_skyPanels[4];
extern CdPath D_80178170_pathBuf[];
extern s32 D_801781B0_deadzoneScale[];
#ifndef DECLARES_D_801783B8_deadzoneEdge
extern s16 D_801783B8_deadzoneEdge[0x400][2];
#endif
extern SkiTime D_80179BB8_racerTimes[];
#ifndef DECLARES_D_80179BD0_padBufs
extern PadRecv D_80179BD0_padBufs[];
#endif
extern SkiTime D_80179C18_record2Times[];
extern MinigamePadAct D_80179C28_padAct[];
extern SkiTime D_80179C38_recordTimes[];
extern s16 D_80179C48_timeFlash[8];
#ifndef DECLARES_D_80179C58_dispEnvs
extern DISPENV D_80179C58_dispEnvs[2];
#endif
#ifndef DECLARES_D_80179C80_drawEnvs
extern DRAWENV D_80179C80_drawEnvs[2];
#endif
extern s16 D_80179D38_rankOrder[];
extern s16 D_80179D48_racerCpuTypes[];
extern s16 D_80179D58_gridOrder[];
extern SkiTime D_80179D68_fastestLapTimes[];

// D_801403F8_raceFlags (MINI1): the session Ski_RaceLoop_80121BD8 runs (its argument) plus per-frame bits. From the
// game's own strings and in-game tests: REPLAY draws the blinking "REPLAY" string; TITLE draws "Press Start button" and
// the title logo (Ski_DrawTitleSprite_8010A2A0, seen in game); RACING is the bit of every raced session (a race read
// 0x40 and showed the 3/2/1/GO banners, seen in game; time trial 0xC0 and Match Race 0x440 carry it too); MATCH_RACE is
// set for every screen behind the title menu's "Match Race" row. From the code: REPLAY_HUD is toggled by R2 in a replay
// and shows the race HUD instead of "REPLAY"; CAMERA_MODE_CHANGED is set only by Ski_UpdateCamera_80117B94 when the
// camera mode changes and cleared every frame. 0x800 stays a number, and so does any mask that holds it.
#define SKI_RACE_REPLAY 0x10
#define SKI_RACE_TITLE 0x20
#define SKI_RACE_RACING 0x40
// Time trial: the LAP TIME / FASTEST LAP HUD and no countdown (seen in game, raceFlags 0xC0); the code skips the 3-2-1 (Ski_SkipCountdown_80123660).
#define SKI_RACE_TIME_TRIAL 0x80
// Set once the racer in rankOrder[2], third place, has finished (Ski_UpdateRanking_80104280, from the code): seen in
// game set in the same VSync as the CPU racers' finished flags (SKI_RACER_FINISHED, written on them by hand); the
// unfinished player got racer flag 0x2000, the HUD froze with the "5th" banner, and the race left for the GAME MENU
// 253 VSyncs later. The ranking stops updating while it is set.
#define SKI_RACE_CALLED 0x8
// Lap bits: 0x2 is set at every lap a racer completes and makes the ranking re-sort the time-trial times; 0x4 only for
// the player's racer outside Match Race, and moves the lap list on (lapFlash, curLap) (from the code). Seen in game:
// the player's lap wrote 0x46 from Ski_UpdateRacer_80112690's lap code, then Ski_UpdateRanking_80104280 wrote 0x44 and
// 0x40 in the same frame, and the HUD's "LAP TIME" list gained a time (curLap 0 -> 1); each CPU racer's lap wrote 0x42
// and then 0x40, never 0x4. Both bits are cleared in the frame that sets them.
#define SKI_RACE_LAP_DONE 0x2
#define SKI_RACE_PLAYER_LAP_DONE 0x4
#define SKI_RACE_REPLAY_HUD 0x100
#define SKI_RACE_CAMERA_MODE_CHANGED 0x200
#define SKI_RACE_MATCH_RACE 0x400

// D_8014040C_options (MINI1): the option rows toggle these bits, and each row prints the first of its two strings
// only while the bit is set ("Vibration ON 1P" / "Vibration OFF 1P", "Stereo" / "Monaural", "Vibration ON 2P" /
// "Vibration OFF 2P"; decoded from MINI1.EXE). 0x200, 0x400 and 0x800 stay numbers (0x100: below).
#define SKI_OPTION_VIBRATION_1P 0x1
#define SKI_OPTION_STEREO 0x2
#define SKI_OPTION_VIBRATION_2P 0x80
// Set again every frame only when Ski_UpdatePads_8011F930's PadGetState returns 6 (Sony's PadStateStable) for the first
// pad; the bit is cleared every frame (from the code), so it reads "pad 1 is connected and stable". Seen in game: set
// on every frame with pad 1 stable, and nothing stored for a disconnected pad 2 (PadStateDiscon). The matching bits for
// FindCTP1 (0x200) and for pad 2 (0x400, 0x800) were not seen set.
#define SKI_OPTION_PAD1_STABLE 0x100
// From the code: Ski_Main_801200C0 (at load) and Ski_RunMode_80121244 (after a race, when the player's racer flags have
// 0x6000) set 0x4000 and 0x8000 together when every course's best rank (D_801404D0_courseRanks) is under 9, and 0x2000
// when every one is 0. A rank is stored | 8 while 0x4000 is clear and Ski_ResetRecords_8012353C starts each at 0xC, so
// before 0x4000 only a first place (8) is under 9, and after it a first place is stored as 0. 0x4000 picks the unlocked
// CPU rival table and the menu background colours; the save stores both (mask 0xC080) but reads back only 0x8000 (mask
// 0x8080), and Ski_ResetRecords_8012353C clears 0x4000 and keeps 0x8000, which nothing else reads; 0x2000 with SELECT
// held at the character select sets D_801403B6_sameCharMode. Seen in game, with the three bits cleared and the ranks
// written by hand: with every rank 0, all three were set again after a race (called by hand) as the game returned to
// its menu, drawn on purple stripes; with every rank 9 they stayed clear and the menu was drawn on teal stripes. The
// rivals and SELECT were not tried.
#define SKI_OPTION_EVERY_COURSE_WON 0x4000
#define SKI_OPTION_EVERY_COURSE_WON_KEPT 0x8000
#define SKI_OPTION_EVERY_COURSE_WON_AGAIN 0x2000

// The clip bits of a projected screen vertex (SPEnt.flag, the scratchpad entries of Ski_DrawTerrainLod0-3 and
// Ski_DrawCellShape_8011A454), from the code: LEFT / RIGHT when the screen x is off that side; a terrain cell or a
// shape is skipped when the AND of its corners' flags is not 0. The terrain's "behind the camera" value 0xF (Lod3:
// nearer than 0x40) is every edge bit and stays a number; BEHIND is the cell drawer's own bit (its word 0x1F0000 when
// the depth is negative), read alone for a one-vertex shape. Ski_DrawTerrainLod4's SPEnt uses the opposite sense.
#define SKI_CLIP_LEFT 0x1
#define SKI_CLIP_RIGHT 0x2
#define SKI_CLIP_BEHIND 0x10

#endif // SKI_H
