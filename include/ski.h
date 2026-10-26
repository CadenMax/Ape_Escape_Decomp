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
    s32 unkC;               // 0x0C terrain height under the racer (<< 2), bilinear from the height map
    s32 unk10;              // 0x10 racer ySpring - y (the spring-follower offset)
    u16 heading;            // 0x14 racer heading >> 8
    s16 unk16;
    s16 angleSmooth0;       // 0x18 racer angleSmooth0 (wrapped to +-0x200)
    s16 angleSmooth1;       // 0x1A racer angleSmooth1 (wrapped to +-0x200)
    s16 angleAvg;           // 0x1C (angle0 + angle1) / 2
    u16 push0;              // 0x1E racer push0 scaled by 1 + (pushBoost & 0x7FFF) / 512 while pushBoost & 0x8000; in
                            //      split screen, a racer not in first place adds itself >> 4 (boost) or >> 2 (no boost)
    u16 push1;              // 0x20 racer push1, scaled the same way
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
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

#endif // SKI_H
