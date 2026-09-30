#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern MATRIX D_800EC0B0_lightColor;
extern MATRIX D_800E79A0_lightColorSaved;

extern void func_80031600(s32 arg0, s32 arg1, s32 arg2);
extern void func_80031620(MATRIX *m);
extern void Matrix_Copy_80015F44(MATRIX *dst, MATRIX *src);

void Light_SetMode_80015D78(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    switch (arg0) {
    case 0:
        func_80031600(0, 0, 0);
        D_800EC0B0_lightColor.m[0][0] = 0x1000;
        D_800EC0B0_lightColor.m[1][0] = 0x1000;
        D_800EC0B0_lightColor.m[2][0] = 0x1000;
        D_800EC0B0_lightColor.m[0][1] = 0x1000;
        D_800EC0B0_lightColor.m[1][1] = 0x1000;
        D_800EC0B0_lightColor.m[2][1] = 0x1000;
        D_800EC0B0_lightColor.m[0][2] = 0;
        D_800EC0B0_lightColor.m[1][2] = 0;
        D_800EC0B0_lightColor.m[2][2] = 0;
        func_80031620(&D_800EC0B0_lightColor);
        break;
    case 1:
        func_80031600(0, 0, 0);
        if ((D_800EC410_game.cameraArea >> 12) == arg0) {
            D_800EC0B0_lightColor.m[0][0] = 0xAAA;
            D_800EC0B0_lightColor.m[1][0] = 0xAAA;
            D_800EC0B0_lightColor.m[2][0] = 0x1000;
        } else {
            D_800EC0B0_lightColor.m[0][0] = 0x1000;
            D_800EC0B0_lightColor.m[1][0] = 0x1000;
            D_800EC0B0_lightColor.m[2][0] = 0x1000;
        }
        D_800EC0B0_lightColor.m[0][1] = 0x1000;
        D_800EC0B0_lightColor.m[1][1] = 0x1000;
        D_800EC0B0_lightColor.m[2][1] = 0x1000;
        D_800EC0B0_lightColor.m[0][2] = 0;
        D_800EC0B0_lightColor.m[1][2] = 0;
        D_800EC0B0_lightColor.m[2][2] = 0;
        func_80031620(&D_800EC0B0_lightColor);
        break;
    case 2:
        Matrix_Copy_80015F44(&D_800E79A0_lightColorSaved, &D_800EC0B0_lightColor);
        func_80031600(0, 0, 0);
        D_800EC0B0_lightColor.m[0][0] = arg1;
        D_800EC0B0_lightColor.m[1][0] = arg2;
        D_800EC0B0_lightColor.m[2][0] = arg3;
        D_800EC0B0_lightColor.m[0][1] = 0x1000;
        D_800EC0B0_lightColor.m[1][1] = 0x1000;
        D_800EC0B0_lightColor.m[2][1] = 0x1000;
        D_800EC0B0_lightColor.m[0][2] = 0;
        D_800EC0B0_lightColor.m[1][2] = 0;
        D_800EC0B0_lightColor.m[2][2] = 0;
        func_80031620(&D_800EC0B0_lightColor);
        break;
    case 3:
        Matrix_Copy_80015F44(&D_800EC0B0_lightColor, &D_800E79A0_lightColorSaved);
        func_80031620(&D_800E79A0_lightColorSaved);
        break;
    }
}
