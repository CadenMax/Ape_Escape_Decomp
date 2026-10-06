#include "ctx.h"

typedef struct Col {
    u8 pad0[0xC];
    s16 r;
    s16 g;
    s16 b;
} Col;

typedef struct Hdr {
    u8 pad0[4];
    s16 nodesOfs;                       // halfword offset of the course node table
    u16 unk6;                           // probably the count of the table at unk4 (stored to the never-read D_800BCF6C)
    s16 nodeCamIdxOfs;                  // halfword offset of the node -> camera index table
    u16 unkA;
    s16 camPointsOfs;                   // halfword offset of the camera points
    u16 unkE;
    u8 pad10[0x10];
    u16 gridAimX;                       // start-grid aim box x
    u16 gridAimZ;                       // start-grid aim box z
    u16 gridAimW;                       // start-grid aim box width
    u16 gridAimD;                       // start-grid aim box depth
    struct {
        u16 x;
        u16 y;
    } pt[5];
    u16 nodeCount;                      // number of course nodes
} Hdr;

extern u8 D_80155940_terrainFogColors[128][256];
extern u8 D_80177E00_cellShadeColors[64][4];
extern Col D_801386DC[];
extern u32 D_800BCF50;
extern u8 *D_800BCF08_courseData;
extern u8 *D_800BCF44_cellIndex;
extern u8 *D_800BCF5C_cellGrid;
extern u8 *D_800BCF48_cellShapes;
extern Hdr *D_800BCF70_courseNodes;
extern s16 D_800BCF40_gridAimX;
extern s16 D_800BCF42_gridAimZ;
extern s16 D_800BCF4C_gridAimW;
extern s16 D_800BCF4E_gridAimD;
extern u16 D_800BCF6C;
extern s16 *D_800BCF68_camPoints;
extern u16 D_800BCF3A_courseNodeCount;
extern u16 D_800BCF38;
extern u16 D_800BCF64;
extern s16 *D_800BCF3C_gateCamIdx;
extern s16 D_80173DD0_gridX[];
extern s16 D_80173DF0_gridZ[];
extern s16 D_80173DE0_gridY[];
extern s16 D_80173DC0_gridAngle[];
extern s32 Ski_GetTerrainHeight_80117324(s32, s32);
extern s32 Ski_Atan2_8011DD7C(s32, s32);

void Ski_InitCourseData_8011A034(s16 idx) {
    s16 i;
    s16 j;
    s16 r;
    s16 g;
    s16 b;
    u8 *p;
    u8 *h;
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
    D_800BCF50 = 0x40000000 | (D_801386DC[idx].b << 16) | (D_801386DC[idx].g << 8) | D_801386DC[idx].r;
    for (i = 0; i < 64; i++) {
        u8 *d = D_80177E00_cellShadeColors[i];
        v = i * 48 / 63 + 0x70;
        d[3] = 0x2C;
        d[0] = v;
        d[1] = v;
        d[2] = v;
    }
    h = D_800BCF08_courseData + *(s32 *)D_800BCF08_courseData;
    D_800BCF44_cellIndex = h + 4;
    D_800BCF5C_cellGrid = h;
    D_800BCF48_cellShapes = h + 0x4004;
    if (*(s16 *)h != 0x40) {
        for (;;) {
        }
    }
    if (((s16 *)D_800BCF5C_cellGrid)[1] != 0x40) {
        for (;;) {
        }
    }
    q1 = (Hdr *)(D_800BCF08_courseData + ((s32 *)D_800BCF08_courseData)[2]);
    D_800BCF70_courseNodes = q1;
    D_800BCF40_gridAimX = q1->gridAimX;
    D_800BCF42_gridAimZ = q1->gridAimZ;
    D_800BCF4C_gridAimW = q1->gridAimW;
    D_800BCF4E_gridAimD = q1->gridAimD;
    for (i = 0; i < 5; i++) {
        D_80173DD0_gridX[i] = ((Hdr *)((u8 *)D_800BCF70_courseNodes + i * 4))->pt[0].x;
        D_80173DF0_gridZ[i] = ((Hdr *)((u8 *)D_800BCF70_courseNodes + i * 4))->pt[0].y;
        D_80173DE0_gridY[i] = Ski_GetTerrainHeight_80117324(D_80173DD0_gridX[i], D_80173DF0_gridZ[i]) >> 10;
        D_80173DC0_gridAngle[i] = -Ski_Atan2_8011DD7C(D_800BCF40_gridAimX + D_800BCF4C_gridAimW / 2 - D_80173DD0_gridX[i], D_800BCF42_gridAimZ + D_800BCF4E_gridAimD / 2 - D_80173DF0_gridZ[i]) + 0x800;
    }
    q2 = D_800BCF70_courseNodes;
    D_800BCF6C = q2->unk6;
    D_800BCF3A_courseNodeCount = q2->nodeCount;
    D_800BCF38 = q2->unkA;
    D_800BCF64 = q2->unkE;
    D_800BCF68_camPoints = (s16 *)q2 + q2->camPointsOfs;
    D_800BCF3C_gateCamIdx = (s16 *)q2 + q2->nodeCamIdxOfs;
    D_800BCF70_courseNodes = (Hdr *)((s16 *)q2 + q2->nodesOfs);
}

// END
