#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Hdr;

extern s16 D_800BCF02;
extern u8 *D_800BCEC4;
extern u16 D_800BCDD4[4];
extern s16 D_800BCFD4;
extern s16 D_800BCFD0;
extern u8 *D_800BCF08;
extern s16 D_800BCEB0;
extern u16 D_800BCEA2;
extern s16 D_8014039C __attribute__((section(".data")));
extern u16 D_80140390 __attribute__((section(".data")));
extern u8 D_80139A64[];
extern u8 D_80139A04[];
extern void Ski_PlayBGM_8011E9FC(s32);
extern void Ski_Free_8011F0D4(u8 *);
extern void Ski_FreeIfSet_8011F198(u8 *);
extern u8 *Ski_LoadFile_8011E4E0(u8 *, s32);
extern void Ski_BuildTerrain_80119268(u8 *, s32, s32);
extern void Ski_LoadTim_8011EC00(u8 *, s32, s32, s32, s32);
extern void func_8012C4F8(s32);
extern void Ski_InitCourseData_8011A034(s32);

void Ski_LoadCourse_8011FF38(s16 arg0, s16 arg1) {
    s32 base;
    s32 off;
    u8 *m;

    if (arg0 >= 0) {
        D_800BCF02 = arg0;
    }
    base = D_800BCF02;
    off = (arg1 != 0) << 8;
    if (arg1 != 0) {
        base += 3;
    }
    Ski_PlayBGM_8011E9FC(-1);
    if (D_800BCEC4 != 0) {
        Ski_Free_8011F0D4(D_800BCEC4);
        D_800BCEC4 = 0;
    }
    D_800BCFD4 = D_800BCDD4[D_800BCF02];
    if (D_800BCFD0 != D_800BCF02 + (s16)off || D_800BCF08 == 0) {
        D_800BCFD0 = D_800BCF02 + off;
        if (D_800BCF08 != 0) {
            Ski_FreeIfSet_8011F198(D_800BCF08);
        }
        m = Ski_LoadFile_8011E4E0(&D_80139A64[D_800BCF02 * 16], 0);
        Ski_BuildTerrain_80119268(m, D_800BCF02, (s16)off);
        Ski_LoadTim_8011EC00(m + ((Hdr *)m)->unk4, -1, -1, -1, -1);
        D_8014039C = D_800BCEB0 * 4;
        D_80140390 = D_800BCEA2;
        Ski_FreeIfSet_8011F198(m);
        D_800BCF08 = Ski_LoadFile_8011E4E0(&D_80139A04[(s16)base * 16], 0);
        Ski_InitCourseData_8011A034(D_800BCF02);
    } else {
        func_8012C4F8(0x1E);
    }
}
