#include "ctx.h"
#include "game.h"

typedef struct {
    u16 start;                          // first frame of the animation
    s16 end;                            // last frame of the animation
} AnimEntry;

typedef struct {
    s8 pad0[0x14];
    MATRIX *boneMats;                   // MATRIX * per bone
    s8 pad18[0xC];
    s32 posX;                           // position
    s32 posY;                           // position
    s32 posZ;                           // position
    s8 pad30[0x2C];
    u16 animFrame;                      // current animation frame
    u16 anim;                           // current animation: index into animTable
    SVECTOR dir;                        // facing direction (Matrix_FromDirXZ_80014824)
    s8 pad68[0x8];
    u16 nextAnim;                       // animation switched to when the current one passes its end frame
    s8 pad72[2];
    AnimEntry *animTable;               // {start, end} frames per animation
    s8 pad78[0x10];
} Actor;

typedef struct {
    u8 pad0[4];
    u16 bone;                           // bone the model hangs on (D_800E9D20_boneMats index)
} Model;

typedef struct {
    Model *model;                       // rigid model header (GadgetModel.model)
    u8 pad4[0xC];
} Obj;

extern Actor D_80137870_actors[2];
extern Obj D_801379C0_attachModels[2];
extern Game D_800EC410_game;
extern MATRIX D_800E7DC0_projVerts;
extern MATRIX D_800E9D20_boneMats[];
extern MATRIX D_800F47F0_poseMats[];
extern s32 D_800F4670_cameraEye, D_800F4678_cameraAt, D_800E7980_viewMatrix, D_800EC3F0_cameraRot;

extern s32 rsin(s32);
extern s32 rcos(s32);
extern void Camera_LookAt_80046690(void *, void *, void *, void *, s32);
extern void Matrix_FromDirXZ_80014824(SVECTOR *, MATRIX *);
extern void Model_PoseBones_800157A0(Actor *, s32);
extern void Model_ProjectVerts_80016A80(Actor *);
extern void Model_Draw_80017CF4(void *, MATRIX *, void *);
extern void Model_DrawWithClut_80017DB4(void *, MATRIX *, void *, s32);
extern void Shadow_Draw_8001F624(s32 *, s32, s32, s32);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Model_ProjectRigid_800161E0(Obj *, MATRIX *, MATRIX *);
extern void ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);
extern void Effect_DrawGlow_8006AC50(SVECTOR *, s32, s32);
extern void Title_DrawBackground_8013654C(void);

// Sways the camera, then animates and draws the title's two characters at
// z 0x200 and -0x200 (Spike with his net, and a monkey in a red siren helmet;
// seen in PCSX-Redux, in-game tests round 14), each with
// an attached rigid model and a shadow, a glow near the second one's pose
// matrix 6, and the background.
void Title_DrawScene_8013674C(void) {
    MATRIX m;
    SVECTOR r;
    SVECTOR v;
    Actor *a;

    a = D_80137870_actors;
    D_800EC410_game.cameraAt.vx = 0;
    D_800EC410_game.cameraAt.vy = -0xDA;
    D_800EC410_game.cameraAt.vz = 0;
    D_800EC410_game.cameraEye.vx = rsin(D_800EC410_game.frame << 3) / 5;
    D_800EC410_game.cameraEye.vy = (rsin(D_800EC410_game.frame << 2) >> 2) - 0x500;
    D_800EC410_game.cameraEye.vz = rcos(D_800EC410_game.frame << 3) / 5;
    Camera_LookAt_80046690(&D_800F4670_cameraEye, &D_800F4678_cameraAt, &D_800E7980_viewMatrix, &D_800EC3F0_cameraRot, 0);

    a->posX = 0;
    a->posY = 0;
    a->posZ = 0x200;
    Matrix_FromDirXZ_80014824(&a->dir, a->boneMats);
    a->animFrame++;
    if (a->animTable[a->anim].end < a->animFrame) {
        a->animFrame = a->animTable[(s16)a->nextAnim].start;
        a->anim = a->nextAnim;
    }

    Model_PoseBones_800157A0(a, 1);
    Model_ProjectVerts_80016A80(a);
    Model_Draw_80017CF4(D_800EC410_game.ot, &D_800E7DC0_projVerts, a);
    Shadow_Draw_8001F624(&a->posX, a->posY, 0x60, 0);
    a++;

    r.vx = 0x400;
    r.vy = 0x400;
    r.vz = 0;
    RotMatrixZYX(&r, &m);
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = 0;
    CompMatrix(&D_800E9D20_boneMats[D_801379C0_attachModels[0].model->bone], &m, &m);
    Model_ProjectRigid_800161E0(&D_801379C0_attachModels[0], &m, &D_800E7DC0_projVerts);
    Model_Draw_80017CF4(D_800EC410_game.ot, &D_800E7DC0_projVerts, &D_801379C0_attachModels[0]);

    a->posX = 0;
    a->posY = 0;
    a->posZ = -0x200;
    Matrix_FromDirXZ_80014824(&a->dir, a->boneMats);
    a->animFrame++;
    if (a->animTable[a->anim].end < a->animFrame) {
        a->animFrame = a->animTable[(s16)a->nextAnim].start;
        a->anim = a->nextAnim;
    }

    Model_PoseBones_800157A0(a, 3);
    Model_ProjectVerts_80016A80(a);
    Model_DrawWithClut_80017DB4(D_800EC410_game.ot, &D_800E7DC0_projVerts, a, 0x400);
    Model_ProjectRigid_800161E0(&D_801379C0_attachModels[1], &D_800E9D20_boneMats[D_801379C0_attachModels[1].model->bone], &D_800E7DC0_projVerts);
    Model_Draw_80017CF4(D_800EC410_game.ot, &D_800E7DC0_projVerts, &D_801379C0_attachModels[1]);
    Shadow_Draw_8001F624(&a->posX, a->posY, 0x40, 0);

    v.vx = 0;
    v.vy = 0x64;
    v.vz = 0;
    ApplyMatrixSV(&D_800F47F0_poseMats[6], &v, &v);
    v.vx += D_800F47F0_poseMats[6].t[0];
    v.vy += 0xDC + D_800F47F0_poseMats[6].t[1];
    v.vz += D_800F47F0_poseMats[6].t[2];
    Effect_DrawGlow_8006AC50(&v, 2, 1);
    Title_DrawBackground_8013654C();
}
