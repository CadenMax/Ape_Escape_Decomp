// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_8014050C_courseLaps
#define DECLARES_D_8014039C_courseMapW
#define DECLARES_D_80140390_courseMapH
#include "ctx.h"
#include "ski.h"
#include "libetc.h"

// Declared as `s16 D_8014050C_courseLaps` (ski.h declares `s16 D_8014050C_courseLaps
// __attribute__((section(".data")))`): the shipped code in this file needs it.
s16 D_8014050C_courseLaps = 0;

// Declared as `s16 D_8014039C_courseMapW __attribute__((section(".data")))` (ski.h declares `s16
// D_8014039C_courseMapW`): the shipped code in this file needs it.
extern s16 D_8014039C_courseMapW __attribute__((section(".data")));

// Declared as `u16 D_80140390_courseMapH __attribute__((section(".data")))` (ski.h declares `s16
// D_80140390_courseMapH`): the shipped code in this file needs it.
extern u16 D_80140390_courseMapH __attribute__((section(".data")));

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
u16 D_8014030C_courseLapCounts[4] = { 4, 4, 3, 0 };
// File names 16 bytes apart: three courses' .GRD files and six .BIN files, CRSnV.BIN for the alternate data
// (Ski_LoadCourse_8011FF38 adds 3 to the course for it).
u8 D_80139A64_courseGrdNames[0x30] =
    "CRS1.GRD;1\0\0\0\0\0\0" "CRS2.GRD;1\0\0\0\0\0\0" "CRS3.GRD;1\0\0\0\0\0\0";
u8 D_80139A04_courseBinNames[0x60] =
    "CRS1.BIN;1\0\0\0\0\0\0" "CRS2.BIN;1\0\0\0\0\0\0" "CRS3.BIN;1\0\0\0\0\0\0"
    "CRS1V.BIN;1\0\0\0\0\0" "CRS2V.BIN;1\0\0\0\0\0" "CRS3V.BIN;1\0\0\0\0\0";

typedef struct {
    s32 unk0;
    s32 timOfs;                         // byte offset of the TIM in the .GRD file
} Hdr;

void Ski_LoadCourse_8011FF38(s16 course, s16 alt) {
    s32 base;
    s32 off;
    u8 *m;

    if (course >= 0) {
        D_8014043A_course = course;
    }

    base = D_8014043A_course;
    off = (alt != 0) << 8;

    if (alt != 0) {
        base += 3;
    }

    Ski_PlayBGM_8011E9FC(-1);

    if (D_801403FC_terrainPrimBufs != 0) {
        Ski_Free_8011F0D4(D_801403FC_terrainPrimBufs);
        D_801403FC_terrainPrimBufs = 0;
    }

    D_8014050C_courseLaps = D_8014030C_courseLapCounts[D_8014043A_course];

    if (D_80140508_loadedCourse != D_8014043A_course + (s16)off || D_80140440_courseData == 0) {
        D_80140508_loadedCourse = D_8014043A_course + off;

        if (D_80140440_courseData != 0) {
            Ski_FreeIfSet_8011F198(D_80140440_courseData);
        }

        m = Ski_LoadFile_8011E4E0((char *)&D_80139A64_courseGrdNames[D_8014043A_course * 16], 0);
        Ski_BuildTerrain_80119268(m, D_8014043A_course, off);
        Ski_LoadTim_8011EC00((u32 *)(m + ((Hdr *)m)->timOfs), -1, -1, -1, -1);
        D_8014039C_courseMapW = D_801403E8_timImageW * 4;
        D_80140390_courseMapH = D_801403DA_timImageH;
        Ski_FreeIfSet_8011F198(m);
        D_80140440_courseData = Ski_LoadFile_8011E4E0((char *)&D_80139A04_courseBinNames[(s16)base * 16], 0);
        Ski_InitCourseData_8011A034(D_8014043A_course);
    } else {
        VSync(0x1E);
    }
}
