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

extern Struct5290 D_800F5290_swim;
extern s32 D_800F52A0_swimShotTimer;
extern MATRIX D_800E7980_viewMatrix;
extern s32 D_800E7DC0_projVerts[];
extern s32 D_800EC1F0_swimShotModel[];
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
    MATRIX mtx;
    MATRIX rotMtx;
    VECTOR scale;
    Unk8005815CSub *shape;
    s32 timer;
    s32 col;
    s32 x;
    s32 y;
    s32 z;
    s32 temp;

    timer = D_800F5290_swim.unk10.w;
    temp = D_800F5290_swim.unk6 + 0x400;
    scale.vx = temp;
    scale.vy = temp;
    scale.vz = temp;
    D_800F5290_swim.unk6 = temp;

    Matrix_Identity_8004639C(&rotMtx);
    func_80030A50(0x400, &rotMtx);
    Matrix_FromDir_8001486C(&D_800F5290_swim.unk8, &mtx);
    func_80030E80(&mtx, &scale);
    func_80031850(&mtx, &rotMtx, &mtx);
    mtx.t[0] = D_800F5290_swim.x;
    mtx.t[1] = D_800F5290_swim.y;
    mtx.t[2] = D_800F5290_swim.z;
    func_8002FF70(&D_800E7980_viewMatrix, &mtx, &mtx);
    Model_ProjectRigid_800161E0(D_800EC1F0_swimShotModel, &mtx, D_800E7DC0_projVerts);

    col = 0xFF;
    if (timer - 10 > 0) {
        col = 0xFF - ((timer - 10) * 51);
        if (col < 0) {
            col = 0;
        }
    }
    col <<= 4;
    Light_SetMode_80015D78(2, col, col, col);

    if (timer < 0x10 || (timer & 1)) {
        Model_Draw_80017CF4(D_800EC418_gameOt, D_800E7DC0_projVerts, D_800EC1F0_swimShotModel);
    }
    Light_SetMode_80015D78(3, 0, 0, 0);

    if (timer < 0x10) {
        x = D_800F5290_swim.x + ((s16)D_800F5290_swim.unk8.unk0 >> 6);
        y = D_800F5290_swim.y + ((s16)D_800F5290_swim.unk8.unk2 >> 6);
        D_800F5290_swim.x = x;
        D_800F5290_swim.y = y;
        z = D_800F5290_swim.z + ((s16)D_800F5290_swim.unk8.unk4 >> 6);
        D_800F5290_swim.z = z;
        if (((Room_AreaAt_80079858(x, y + 0x20, z) & 0xFFFF) >> 12) != 1) {
            timer = 0x10;
        } else if (Ground_GetHeight_80043420(x, y, z) < y) {
            timer = 0x10;
        } else if (D_800EC410_game.unk815A != 0xB) {
            if (D_800EC2A0_player.cookies > 0) {
                shape = Collision_AllocShape_80072280();
                if (shape != 0) {
                    shape->unk18 = D_800F5290_swim.unk8;
                    shape->unk0 = D_800F5290_swim.x;
                    shape->unk4 = D_800F5290_swim.y;
                    shape->unk8 = D_800F5290_swim.z;
                    shape->unk20 = D_800F5290_swim.unk10.h << 4;
                    Collision_Set_80071EA4(8, shape, &D_800EC2A0_player);
                    shape->unk24 = 0x100;
                    shape->unk26 = 0;
                }
            }
        }
    }

    if (timer++ >= 0x15) {
        D_800F52A0_swimShotTimer = 0;
    } else {
        D_800F52A0_swimShotTimer = timer;
    }
    if (timer < 0x10) {
        Effect_Spawn_80069918(0x14, &D_800F5290_swim);
        Effect_Spawn_80069918(0x12, &D_800F5290_swim);
        Effect_Spawn_80069918(0x15, &D_800F5290_swim);
    }
}
