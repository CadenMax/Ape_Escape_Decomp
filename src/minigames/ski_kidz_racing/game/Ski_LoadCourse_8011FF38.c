#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 timOfs;                         // byte offset of the TIM in the .GRD file
} Hdr;

extern s16 D_8014043A_course;
extern u8 *D_801403FC_terrainPrimBufs;
extern u16 D_8014030C_courseLapCounts[4];
extern s16 D_8014050C_courseLaps;
extern s16 D_80140508_loadedCourse;
extern u8 *D_80140440_courseData;
extern s16 D_801403E8_timImageW;
extern u16 D_801403DA_timImageH;
extern s16 D_8014039C_courseMapW __attribute__((section(".data")));
extern u16 D_80140390_courseMapH __attribute__((section(".data")));
extern u8 D_80139A64_courseGrdNames[];
extern u8 D_80139A04_courseBinNames[];
extern void Ski_PlayBGM_8011E9FC(s16 bgm);
extern void Ski_Free_8011F0D4(void *ptr);
extern void Ski_FreeIfSet_8011F198(void *ptr);
extern u8 *Ski_LoadFile_8011E4E0(u8 *, s32);
extern void Ski_BuildTerrain_80119268(u8 *data, s32 arg1, s16 flag);
extern void Ski_LoadTim_8011EC00(u8 *, s32, s32, s32, s32);
extern void VSync(s32);
extern void Ski_InitCourseData_8011A034(s16 idx);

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

        m = Ski_LoadFile_8011E4E0(&D_80139A64_courseGrdNames[D_8014043A_course * 16], 0);
        Ski_BuildTerrain_80119268(m, D_8014043A_course, off);
        Ski_LoadTim_8011EC00(m + ((Hdr *)m)->timOfs, -1, -1, -1, -1);
        D_8014039C_courseMapW = D_801403E8_timImageW * 4;
        D_80140390_courseMapH = D_801403DA_timImageH;
        Ski_FreeIfSet_8011F198(m);
        D_80140440_courseData = Ski_LoadFile_8011E4E0(&D_80139A04_courseBinNames[(s16)base * 16], 0);
        Ski_InitCourseData_8011A034(D_8014043A_course);
    } else {
        VSync(0x1E);
    }
}
