#include "ctx.h"
#include "game.h"

extern void Matrix_Identity_8004639C(MATRIX *m);
extern void func_80030E80(MATRIX *m, VECTOR *v);
extern void func_8002FF70(MATRIX *m0, MATRIX *m1, MATRIX *m2);
extern void RoomModel_Project_8001610C(void *a, MATRIX *m, void *c);
extern void RoomModel_Draw_80017F1C(s32 a, void *b, void *c, s32 d);
extern void func_8002FCE0(SVECTOR *r, MATRIX *m);

extern Game D_800EC410_game;
extern s8 D_8013FC38[];
extern u8 D_80140260[];
extern u8 D_800E7DC0_projVerts[];
extern MATRIX D_800E7980_viewMatrix;

void GalaxyMonkey_HowToDrawSticks_8013CDE8(void) {
    MATRIX sp10;
    MATRIX sp30;
    VECTOR sp50;
    SVECTOR sp60;
    s32 t;

    if (D_800EC410_game.frame < 0x781) {
        Matrix_Identity_8004639C(&sp10);
        sp10.t[0] = -0x30;
        t = D_800EC410_game.frame;
        if ((u32)t < 0x680) {
            sp10.t[1] = 0x50;
        } else {
            sp10.t[1] = t - 0x630;
        }
        sp10.t[2] = 0x180;
        sp50.vx = 0x400;
        sp50.vy = 0x400;
        sp50.vz = 0x400;
        func_80030E80(&sp10, &sp50);
        func_8002FF70(&sp10, &D_800E7980_viewMatrix, &sp10);
        RoomModel_Project_8001610C(D_80140260, &sp10, D_800E7DC0_projVerts);
        RoomModel_Draw_80017F1C((s32)D_800EC410_game.ot + 0x100, D_800E7DC0_projVerts, D_80140260, 0);

        Matrix_Identity_8004639C(&sp30);
        sp60.vz = 0;
        sp60.vx = D_8013FC38[0x23] * 4;
        sp60.vy = -(D_8013FC38[0x22] * 4);
        sp10.t[2] -= 0x10;
        func_8002FCE0(&sp60, &sp30);
        func_8002FF70(&sp10, &sp30, &sp30);
        RoomModel_Project_8001610C(D_80140260 - 0x20, &sp30, D_800E7DC0_projVerts);
        RoomModel_Draw_80017F1C((s32)D_800EC410_game.ot, D_800E7DC0_projVerts, D_80140260 - 0x20, 0);

        Matrix_Identity_8004639C(&sp10);
        sp10.t[0] = 0x30;
        t = D_800EC410_game.frame;
        if ((u32)t < 0x680) {
            sp10.t[1] = 0x50;
        } else {
            sp10.t[1] = t - 0x630;
        }
        sp10.t[2] = 0x180;
        sp50.vx = 0x400;
        sp50.vy = 0x400;
        sp50.vz = 0x400;
        func_80030E80(&sp10, &sp50);
        func_8002FF70(&sp10, &D_800E7980_viewMatrix, &sp10);
        RoomModel_Project_8001610C(D_80140260, &sp10, D_800E7DC0_projVerts);
        RoomModel_Draw_80017F1C((s32)D_800EC410_game.ot + 0x100, D_800E7DC0_projVerts, D_80140260, 0);

        Matrix_Identity_8004639C(&sp30);
        sp60.vz = 0;
        sp60.vx = D_8013FC38[0x21] * 4;
        sp60.vy = -(D_8013FC38[0x20] * 4);
        sp10.t[2] -= 0x10;
        func_8002FCE0(&sp60, &sp30);
        func_8002FF70(&sp10, &sp30, &sp30);
        RoomModel_Project_8001610C(D_80140260 - 0x20, &sp30, D_800E7DC0_projVerts);
        RoomModel_Draw_80017F1C((s32)D_800EC410_game.ot, D_800E7DC0_projVerts, D_80140260 - 0x20, 0);
    }
}
