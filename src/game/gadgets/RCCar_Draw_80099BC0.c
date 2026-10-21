#include "ctx.h"
#include "game.h"
#include "rccar.h"

typedef struct {
    s16 m[3][3];
    s32 t[3];
} Mat;

typedef struct {
    u8 pad0[6];
    u16 vertCount;                      // RigidModelHdr.vertCount
} Obj6;

typedef struct {
    Obj6 *model;                        // GadgetModel.model
} UnkEC1D0;

typedef struct {
    u8 data[0x4078];
} GfxBuf;

extern RCCar D_800F5AE0_rcCar;
extern Mat D_800E7980_viewMatrix;
extern UnkEC1D0 D_800EC1D0_rcCarModel;
extern u8 D_800E7DC0_projVerts[];
extern Game D_800EC410_game;
extern s8 D_800EC392_heldGadget;

extern void Matrix_FromDirYAxis_80014AA4(SVECTOR *, SVECTOR *, Mat *, s32);
extern void CompMatrix(Mat *, Mat *, Mat *);
extern void Model_ProjectRigid_800161E0(UnkEC1D0 *, Mat *, u8 *);
extern void Model_RainbowColours_8001D4C8(u8 *, s32);
extern void Model_DrawRainbow_8001D550(GfxBuf *, u8 *, UnkEC1D0 *);
extern void Model_Draw_80017CF4(GfxBuf *, u8 *, UnkEC1D0 *);
extern void RCCar_DrawSignal_8006D0A4(void);

// Draws the RC Car (D_800F5AE0_rcCar) when it is active (rainbow colours
// while spawnTimer > 0), then RCCar_DrawSignal. While gadget 7 is not held it
// also zeroes moveX/moveZ and adds 7 to moveY. Game_InGame calls it right
// after RCCar_Update (which it skips while freezeFlags & 1).
void RCCar_Draw_80099BC0(void) {
    Mat m;
    RCCar *p;
    UnkEC1D0 *o;
    u8 *w;
    s32 tt;

    p = &D_800F5AE0_rcCar;
    // nested do/while(0): loop-depth weight puts p in s1 ahead of o; needed for the byte match
    do { do { do { tt = p->active; } while (0); } while (0); } while (0);
    if (tt == 0) {
        return;
    }

    Matrix_FromDirYAxis_80014AA4(&p->dir, &p->yAxis, &m, 0);
    m.t[0] = p->posX;
    m.t[1] = p->posY;
    m.t[2] = p->posZ;
    CompMatrix(&D_800E7980_viewMatrix, &m, &m);
    // identical arms: the join stops cse turning o->unk0 into a %hi-based load
    if (p) {
        o = &D_800EC1D0_rcCarModel;
    } else {
        o = &D_800EC1D0_rcCarModel;
    }

    w = D_800E7DC0_projVerts;
    Model_ProjectRigid_800161E0(o, &m, w);

    if (p->spawnTimer > 0) {
        s32 k = o->model->vertCount;
        // do{}while(0) nests are global-alloc priority dials (w > p > o)
        do {
            Model_RainbowColours_8001D4C8(w, k);
            Model_DrawRainbow_8001D550((GfxBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, w, o);
        } while (0);
    } else {
        Model_Draw_80017CF4((GfxBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, w, o);
    }

    if (D_800EC392_heldGadget != 7) {
        D_800F5AE0_rcCar.moveX = 0;
        D_800F5AE0_rcCar.moveZ = 0;
        D_800F5AE0_rcCar.moveY += 7;
    }

    RCCar_DrawSignal_8006D0A4();
}
