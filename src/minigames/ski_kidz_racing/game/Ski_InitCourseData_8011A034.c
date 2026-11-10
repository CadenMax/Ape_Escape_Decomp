// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80155940_terrainFogColors
#define DECLARES_D_801404A8_courseNodes
#include "ctx.h"
#include "ski.h"

// Declared as `u8 D_80155940_terrainFogColors[128][256]` (ski.h declares `u32 D_80155940_terrainFogColors[][64]`): the
// shipped code in this file needs it.
extern u8 D_80155940_terrainFogColors[128][256];

// Declared as `SkiCourseNode *D_801404A8_courseNodes` (ski.h declares `SkiCourseNode *D_801404A8_courseNodes
// __attribute__((section(".data")))`): the shipped code in this file needs it.
SkiCourseNode *D_801404A8_courseNodes = 0;

typedef struct Col {
    u8 pad0[0xC];
    s16 r;
    s16 g;
    s16 b;
} Col;

// The course's cell section (offset in the course data's first word): a 64 x 64 index of halfword offsets
// into the cell shapes that follow it (Ski_DrawCellShape_8011A454).
typedef struct CellGrid {
    s16 unk0;                           // unk0 and unk2 must both be 0x40, the index's side
    s16 unk2;
    s32 index[64 * 64];                 // 0x4
    s16 shapes[1];                      // 0x4004
} CellGrid;

// The course data's head: byte offsets of its sections (cell grid, -, course header, BGM sequence).
typedef struct CourseFile {
    s32 cellsOfs;                       // CellGrid (Ski_InitCourseData_8011A034)
    s32 unk4;
    s32 hdrOfs;                         // the course header: nodes, gates, start line (Ski_InitCourseData_8011A034)
    s32 bgmOfs;                         // the course's BGM sequence (Ski_PlayBGM_8011E9FC)
} CourseFile;

typedef struct Hdr {
    u8 pad0[4];
    s16 nodesOfs;                       // halfword offset of the course node table
    u16 unk6;                           // stored to D_801404A4_courseNodeTotal; a racer that has run all laps gets cpuNode = it - 2 (Ski_CpuSetTargets_8010CD7C)
    s16 gatesOfs;                       // halfword offset of the gate table (12-byte gate lines; byte +0xA = camera point index)
    u16 gateCount;
    s16 camPointsOfs;                   // halfword offset of the camera points
    u16 unkE;
    u8 pad10[0x10];
    u16 startLineX;                     // start/finish line: a point and a vector; the grid racers aim at its midpoint,
    u16 startLineZ;                     // and Ski_UpdateRacer counts a lap when a racer crosses it
    u16 startLineDX;
    u16 startLineDZ;
    struct {
        u16 x;
        u16 y;
    } pt[5];

    u16 nodeCount;                      // number of course nodes
} Hdr;

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
// per course, 0x12 bytes each; only r/g/b (+0xC) are read, to build D_80140488
Col D_801386DC[] = {
    { { 112, 0, 212, 0, 176, 0, 248, 0, 255, 0, 236, 0 }, 128, 140, 160 },
    { { 224, 0, 168, 0, 196, 0, 255, 0, 240, 0, 248, 0 }, 160, 140, 190 },
    { { 144, 0, 144, 0, 232, 0, 240, 0, 240, 0, 255, 0 }, 140, 160, 190 },
    { { 224, 0, 168, 0, 196, 0, 255, 0, 240, 0, 248, 0 }, 160, 140, 190 },
};
// 0x40000000 | the course's B << 16 | G << 8 | R (D_801386DC); nothing reads it
u32 D_80140488 = 0;
CellGrid *D_80140494_cellGrid = 0;
// the course header's +0xE (Hdr.unkE); nothing reads it
u16 D_8014049C = 0;

// Data other files use too (declared in their headers), defined in the file that owns it.
u16 D_80140470_gateCount = 0;
u16 D_80140472_courseNodeCount = 0;
SkiGate *D_80140474_gates = 0;
s16 D_80140478_startLineX = 0;
s16 D_8014047A_startLineZ = 0;
s32 *D_8014047C_cellIndex = 0;
s16 *D_80140480_cellShapes = 0;
s16 D_80140484_startLineDX = 0;
s16 D_80140486_startLineDZ = 0;
SkiCamPoint *D_801404A0_camPoints = 0;
u8 D_80177E00_cellShadeColors[64][4];

void Ski_InitCourseData_8011A034(s16 idx) {
    s16 i;
    s16 j;
    s16 r;
    s16 g;
    s16 b;
    CellGrid *h;
    Hdr *q1;
    Hdr *q2;
    s32 v;

    for (i = 0; i < 128; i++) {
        for (j = 0; j < 64; j++) {
            r = j * 41 * 4 / 64 + 0x48;
            g = j * 17 * 8 / 64 + 0x60;
            b = j * 15 * 4 / 64 + 0xB4;
            { u8 *p = (u8 *)D_80155940_terrainFogColors + (j * 4 + (i << 8));
            p[0] = r + (0x90 - r) * i / 128;
            p[1] = g + (0xA0 - g) * i / 128;
            p[2] = b + (0xC4 - b) * i / 128;
            p[3] = 0x3C; }
        }
    }

    D_80140488 = 0x40000000 | (D_801386DC[idx].b << 16) | (D_801386DC[idx].g << 8) | D_801386DC[idx].r;

    for (i = 0; i < 64; i++) {
        u8 *d = D_80177E00_cellShadeColors[i];
        v = i * 48 / 63 + 0x70;
        d[3] = 0x2C;
        d[0] = v;
        d[1] = v;
        d[2] = v;
    }

    h = (CellGrid *)(D_80140440_courseData + ((CourseFile *)D_80140440_courseData)->cellsOfs);
    D_8014047C_cellIndex = h->index;
    D_80140494_cellGrid = h;
    D_80140480_cellShapes = h->shapes;

    // *&: a plain member load is scheduled ahead of the D_80140494_cellGrid store; needed for the byte match
    if (*&h->unk0 != 0x40) {
        for (;;) {
        }
    }

    if (D_80140494_cellGrid->unk2 != 0x40) {
        for (;;) {
        }
    }

    q1 = (Hdr *)(D_80140440_courseData + ((CourseFile *)D_80140440_courseData)->hdrOfs);
    D_801404A8_courseNodes = (SkiCourseNode *)q1;
    D_80140478_startLineX = q1->startLineX;
    D_8014047A_startLineZ = q1->startLineZ;
    D_80140484_startLineDX = q1->startLineDX;
    D_80140486_startLineDZ = q1->startLineDZ;

    for (i = 0; i < 5; i++) {
        D_80173DD0_gridX[i] = ((Hdr *)((u8 *)D_801404A8_courseNodes + i * 4))->pt[0].x;
        D_80173DF0_gridZ[i] = ((Hdr *)((u8 *)D_801404A8_courseNodes + i * 4))->pt[0].y;
        D_80173DE0_gridY[i] = Ski_GetTerrainHeight_80117324(D_80173DD0_gridX[i], D_80173DF0_gridZ[i]) >> 10;
        D_80173DC0_gridAngle[i] = -Ski_Atan2_8011DD7C(D_80140478_startLineX + D_80140484_startLineDX / 2 - D_80173DD0_gridX[i], D_8014047A_startLineZ + D_80140486_startLineDZ / 2 - D_80173DF0_gridZ[i]) + 0x800;
    }

    q2 = (Hdr *)D_801404A8_courseNodes;
    D_801404A4_courseNodeTotal = q2->unk6;
    D_80140472_courseNodeCount = q2->nodeCount;
    D_80140470_gateCount = q2->gateCount;
    D_8014049C = q2->unkE;
    D_801404A0_camPoints = (SkiCamPoint *)((s16 *)q2 + q2->camPointsOfs);
    D_80140474_gates = (SkiGate *)((s16 *)q2 + q2->gatesOfs);
    D_801404A8_courseNodes = (SkiCourseNode *)((s16 *)q2 + q2->nodesOfs);
}

// END
