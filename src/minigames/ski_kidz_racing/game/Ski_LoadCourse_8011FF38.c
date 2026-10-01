#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 timOfs;                         // byte offset of the TIM in the .GRD file
} Hdr;

extern s16 D_800BCF02_course;
extern u8 *D_800BCEC4_skyBuf;
extern u16 D_800BCDD4_courseLapCounts[4];
extern s16 D_800BCFD4_courseLaps;
extern s16 D_800BCFD0_loadedCourse;
extern u8 *D_800BCF08_courseData;
extern s16 D_800BCEB0_timImageW;
extern u16 D_800BCEA2_timImageH;
extern s16 D_8014039C_courseMapW __attribute__((section(".data")));
extern u16 D_80140390_courseMapH __attribute__((section(".data")));
extern u8 D_80139A64_courseGrdNames[];
extern u8 D_80139A04_courseBinNames[];
extern void Ski_PlayBGM_8011E9FC(s32);
extern void Ski_Free_8011F0D4(u8 *);
extern void Ski_FreeIfSet_8011F198(u8 *);
extern u8 *Ski_LoadFile_8011E4E0(u8 *, s32);
extern void Ski_BuildTerrain_80119268(u8 *, s32, s32);
extern void Ski_LoadTim_8011EC00(u8 *, s32, s32, s32, s32);
extern void func_8012C4F8(s32);
extern void Ski_InitCourseData_8011A034(s32);

void Ski_LoadCourse_8011FF38(s16 course, s16 alt) {
    s32 base;
    s32 off;
    u8 *m;

    if (course >= 0) {
        D_800BCF02_course = course;
    }
    base = D_800BCF02_course;
    off = (alt != 0) << 8;
    if (alt != 0) {
        base += 3;
    }
    Ski_PlayBGM_8011E9FC(-1);
    if (D_800BCEC4_skyBuf != 0) {
        Ski_Free_8011F0D4(D_800BCEC4_skyBuf);
        D_800BCEC4_skyBuf = 0;
    }
    D_800BCFD4_courseLaps = D_800BCDD4_courseLapCounts[D_800BCF02_course];
    if (D_800BCFD0_loadedCourse != D_800BCF02_course + (s16)off || D_800BCF08_courseData == 0) {
        D_800BCFD0_loadedCourse = D_800BCF02_course + off;
        if (D_800BCF08_courseData != 0) {
            Ski_FreeIfSet_8011F198(D_800BCF08_courseData);
        }
        m = Ski_LoadFile_8011E4E0(&D_80139A64_courseGrdNames[D_800BCF02_course * 16], 0);
        Ski_BuildTerrain_80119268(m, D_800BCF02_course, (s16)off);
        Ski_LoadTim_8011EC00(m + ((Hdr *)m)->timOfs, -1, -1, -1, -1);
        D_8014039C_courseMapW = D_800BCEB0_timImageW * 4;
        D_80140390_courseMapH = D_800BCEA2_timImageH;
        Ski_FreeIfSet_8011F198(m);
        D_800BCF08_courseData = Ski_LoadFile_8011E4E0(&D_80139A04_courseBinNames[(s16)base * 16], 0);
        Ski_InitCourseData_8011A034(D_800BCF02_course);
    } else {
        func_8012C4F8(0x1E);
    }
}
