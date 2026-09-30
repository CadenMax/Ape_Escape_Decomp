#include "ctx.h"
#include "game.h"
#include "player.h"

typedef struct Vec8 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Vec8;

typedef union U10 {
    s32 w;
    u16 h;
} U10;

typedef struct Unk8005815CSub {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    Vec8 unk18;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Unk8005815CSub;

typedef struct Struct5290 {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
    Vec8 unk8;
    U10 unk10;
} Struct5290;

extern Struct5290 D_800F5290;
extern s32 D_800F52A0;
extern MATRIX D_800E7980_viewMatrix;
extern s32 D_800E7DC0_projVerts[];
extern s32 D_800EC1F0[];
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern void *D_800EC418_gameOt;

extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_80030A50(s32, MATRIX *);
extern void Matrix_FromDir_8001486C(Vec8 *, MATRIX *);
extern void func_80030E80(MATRIX *, VECTOR *);
extern void func_80031850(MATRIX *, MATRIX *, MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void Model_ProjectRigid_800161E0(void *, void *, void *);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Model_Draw_80017CF4(void *, void *, void *);
extern s32 Room_AreaAt_80079858(s32, s32, s32);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern Unk8005815CSub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern void Effect_Spawn_80069918(s32, void *);

void Swim_CaptureShotUpdate_8007C72C(void) {
    MATRIX sp10;
    MATRIX sp30;
    VECTOR sp50;
    Unk8005815CSub *p;
    s32 var_s4;
    s32 col;
    s32 x;
    s32 y;
    s32 z;
    s32 temp;

    var_s4 = D_800F5290.unk10.w;
    temp = D_800F5290.unk6 + 0x400;
    sp50.vx = temp;
    sp50.vy = temp;
    sp50.vz = temp;
    D_800F5290.unk6 = temp;

    Matrix_Identity_8004639C(&sp30);
    func_80030A50(0x400, &sp30);
    Matrix_FromDir_8001486C(&D_800F5290.unk8, &sp10);
    func_80030E80(&sp10, &sp50);
    func_80031850(&sp10, &sp30, &sp10);
    sp10.t[0] = D_800F5290.x;
    sp10.t[1] = D_800F5290.y;
    sp10.t[2] = D_800F5290.z;
    func_8002FF70(&D_800E7980_viewMatrix, &sp10, &sp10);
    Model_ProjectRigid_800161E0(D_800EC1F0, &sp10, D_800E7DC0_projVerts);

    col = 0xFF;
    if (var_s4 - 10 > 0) {
        col = 0xFF - ((var_s4 - 10) * 51);
        if (col < 0) {
            col = 0;
        }
    }
    col <<= 4;
    Light_SetMode_80015D78(2, col, col, col);

    if (var_s4 < 0x10 || (var_s4 & 1)) {
        Model_Draw_80017CF4(D_800EC418_gameOt, D_800E7DC0_projVerts, D_800EC1F0);
    }
    Light_SetMode_80015D78(3, 0, 0, 0);

    if (var_s4 < 0x10) {
        x = D_800F5290.x + ((s16)D_800F5290.unk8.unk0 >> 6);
        y = D_800F5290.y + ((s16)D_800F5290.unk8.unk2 >> 6);
        D_800F5290.x = x;
        D_800F5290.y = y;
        z = D_800F5290.z + ((s16)D_800F5290.unk8.unk4 >> 6);
        D_800F5290.z = z;
        if (((Room_AreaAt_80079858(x, y + 0x20, z) & 0xFFFF) >> 12) != 1) {
            var_s4 = 0x10;
        } else if (Ground_GetHeight_80043420(x, y, z) < y) {
            var_s4 = 0x10;
        } else if (D_800EC410_game.unk815A != 0xB) {
            if (D_800EC2A0_player.cookies > 0) {
                p = Collision_AllocShape_80072280();
                if (p != 0) {
                    p->unk18 = D_800F5290.unk8;
                    p->unk0 = D_800F5290.x;
                    p->unk4 = D_800F5290.y;
                    p->unk8 = D_800F5290.z;
                    p->unk20 = D_800F5290.unk10.h << 4;
                    Collision_Set_80071EA4(8, p, &D_800EC2A0_player);
                    p->unk24 = 0x100;
                    p->unk26 = 0;
                }
            }
        }
    }

    if (var_s4++ >= 0x15) {
        D_800F52A0 = 0;
    } else {
        D_800F52A0 = var_s4;
    }
    if (var_s4 < 0x10) {
        Effect_Spawn_80069918(0x14, &D_800F5290);
        Effect_Spawn_80069918(0x12, &D_800F5290);
        Effect_Spawn_80069918(0x15, &D_800F5290);
    }
}
