#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct UnkEC410Entry {
    s8 unk0[16504];
} UnkEC410Entry;

typedef struct {
    u16 min;
    u16 max;
    s32 pad;
} Range;

typedef struct {
    u8 pad0[4];
    u16 bone;                           // 0x04 bone the rigid model hangs on (RigidModelHdr.bone)
} ModelHdr;

typedef struct {
    ModelHdr *model;                    // 0x00 model header (GadgetModel.model)
    s32 pad[3];
} Model;

typedef struct {
    u8 pad0[0x14];
    MATRIX *boneMats;                   // 0x14 MATRIX * per bone
    u8 pad18[0x24 - 0x18];
    s32 posX;                           // 0x24 position x
    s32 posY;                           // 0x28 position y
    s32 posZ;                           // 0x2C position z
    u8 pad30[0x5C - 0x30];
    u16 animFrame;                      // 0x5C animation frame, wraps between captureAnims->min and max
    u16 animId;                         // 0x5E index into D_800B4E60_captureAnims (monkey.h animId)
    SVECTOR dir;                        // 0x60 facing direction (first vector of Matrix_FromDirUp)
    SVECTOR up;                         // 0x68 up vector (second vector of Matrix_FromDirUp, as Player.up)
} Main;

typedef struct {
    s16 bone;                           // 0x00 D_800E9D20_boneMats index whose matrix projects the point
    s16 vert;                           // 0x02 index of the projected vertex (8 bytes) the point overwrites
    SVECTOR point;                      // 0x04 point in bone space
} Joint;

typedef struct {
    u8 pad0[0x6C];
    SVECTOR *unk6C;
} Obj6C;

extern Game D_800EC410_game;
extern Obj6C D_800EC1A0_waterNetModel;
extern MATRIX D_800E9F00_gadgetBoneMat;
extern s32 D_800E7DC0_projVerts[];
extern UnkEC410Entry *D_800EC418_gameOt;
extern SwimState D_800F5290_swim;
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800F49D0_gadgetPoseMat;
extern MATRIX D_800E9D20_boneMats[];
extern SVECTOR *D_800EC13C_timeNetVerts;
extern Main D_800F5170_captureModel;
extern Range *D_800B4E60_captureAnims;
extern s16 D_800F5234_captureTimer;
extern u8 D_800AECD8_variantAttachModel[];
extern Model D_800F46F0_monkeyAttachModels[];
extern Model D_800EC200_captureNetSwimModel;
extern Model D_800EC130_timeNetModel;
extern Joint D_800B2268_captureNetJointsSwim[];
extern Joint D_800B2220_captureNetJoints[];

extern s32 Player_IsSwimming_80068BDC(void);
extern void Model_ProjectRigid_800161E0(void *, MATRIX *, s32 *);
extern void Model_Draw_80017CF4(UnkEC410Entry *, s32 *, void *);
extern void Matrix_FromDir_8001486C(SVECTOR *, MATRIX *);
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void func_80031250(SVECTOR *, SVECTOR *, s32 *);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void Matrix_FromDirUp_80014AA4(SVECTOR *, SVECTOR *, MATRIX *, s32);
extern void func_800305D0(MATRIX *, VECTOR *);
extern void func_800308B0(s32, MATRIX *);
extern void Anim_SampleEntry_80014F10(Main *, Range *);
extern void Model_BuildBoneMats_80015524(Main *, s32);
extern void Model_ProjectVerts_80016A80(Main *);
extern s32 Monkey_CaughtVariant_80032E78(void);
extern void Model_DrawWithClut_80017DB4(UnkEC410Entry *, s32 *, Main *, s32);
extern s32 func_80031350(SVECTOR *, s32 *, s32 *, s32 *);

void Capture_Draw_8007BD98(void) {
    MATRIX m;
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    SVECTOR mid;
    SVECTOR d1;
    SVECTOR unused;
    SVECTOR d2;
    VECTOR sc;
    s32 flag;
    SVECTOR *pts;
    s32 i0;
    s32 i1;
    s32 i2;
    s32 k;
    s32 t;
    Model *mdl;
    Model *mdl2;
    Joint *j;
    s32 i;
    s32 *buf;

    if (Player_IsSwimming_80068BDC() != 0) {
        Model_ProjectRigid_800161E0(&D_800EC1A0_waterNetModel, &D_800E9F00_gadgetBoneMat, D_800E7DC0_projVerts);
        Model_Draw_80017CF4(D_800EC418_gameOt, D_800E7DC0_projVerts, &D_800EC1A0_waterNetModel);
        i1 = 0xC;
        i2 = 0xB;
        Matrix_FromDir_8001486C(&D_800F5290_swim.dir, &m);
        m.t[0] = D_800F5290_swim.x;
        m.t[1] = D_800F5290_swim.y;
        m.t[2] = D_800F5290_swim.z;
        func_8002FB20(&m);
        func_8002FB50(&m);
        func_8002FF70(&D_800E7980_viewMatrix, &m, &m);
        pts = D_800EC1A0_waterNetModel.unk6C;
        i0 = 2;
    } else {
        m = D_800E9D20_boneMats[15];
        func_8002FB20(&D_800F49D0_gadgetPoseMat);
        func_8002FB50(&D_800F49D0_gadgetPoseMat);
        i0 = 0;
        i1 = 0x51;
        i2 = 8;
        pts = D_800EC13C_timeNetVerts;
    }
    if (D_800EC410_game.level == 0x20) {
        return;
    }
    func_80031250(&pts[i0], &a, &flag);
    func_80031250(&pts[i1], &b, &flag);
    func_80031250(&pts[i2], &c, &flag);
    D_800F5170_captureModel.animId = 0;
    mid.vx = (a.vx + c.vx) / 2;
    mid.vy = (a.vy + c.vy) / 2;
    mid.vz = (a.vz + c.vz) / 2;
    D_800F5170_captureModel.posX = mid.vx;
    D_800F5170_captureModel.posY = mid.vy;
    D_800F5170_captureModel.posZ = mid.vz;
    d1.vx = mid.vx - b.vx;
    d1.vy = mid.vy - b.vy;
    d1.vz = mid.vz - b.vz;
    d2.vx = a.vx - mid.vx;
    d2.vy = a.vy - mid.vy;
    d2.vz = a.vz - mid.vz;
    D_800F5170_captureModel.animFrame++;
    if (D_800F5170_captureModel.animFrame < D_800B4E60_captureAnims->min || D_800B4E60_captureAnims->max < D_800F5170_captureModel.animFrame) {
        D_800F5170_captureModel.animFrame = D_800B4E60_captureAnims->min;
    }
    func_80030200(&d1, &D_800F5170_captureModel.up);
    func_80030200(&d2, &D_800F5170_captureModel.dir);
    Matrix_FromDirUp_80014AA4(&D_800F5170_captureModel.dir, &D_800F5170_captureModel.up, D_800F5170_captureModel.boneMats, 0);
    if (D_800F5234_captureTimer > 0) {
        if (D_800F5234_captureTimer < 9) {
            k = (D_800F5234_captureTimer << 12) / 9;
            sc.vz = k;
            sc.vx = k;
            sc.vy = 0x2000 - k;
            func_800305D0(D_800F5170_captureModel.boneMats, &sc);
            func_800308B0(k * 2, D_800F5170_captureModel.boneMats);
        }
        Anim_SampleEntry_80014F10(&D_800F5170_captureModel, &D_800B4E60_captureAnims[D_800F5170_captureModel.animId]);
        Model_BuildBoneMats_80015524(&D_800F5170_captureModel, 1);
        Model_ProjectVerts_80016A80(&D_800F5170_captureModel);
        t = Monkey_CaughtVariant_80032E78();
        Model_DrawWithClut_80017DB4((UnkEC410Entry *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, &D_800F5170_captureModel, t);
        mdl2 = &D_800F46F0_monkeyAttachModels[D_800AECD8_variantAttachModel[t >> 6]];
        Model_ProjectRigid_800161E0(mdl2, &D_800E9D20_boneMats[mdl2->model->bone], D_800E7DC0_projVerts);
        Model_Draw_80017CF4((UnkEC410Entry *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, mdl2);
    }
    if (Player_IsSwimming_80068BDC() != 0) {
        mdl = &D_800EC200_captureNetSwimModel;
        j = D_800B2268_captureNetJointsSwim;
    } else {
        mdl = &D_800EC130_timeNetModel;
        j = D_800B2220_captureNetJoints;
    }
    if (D_800F5234_captureTimer < 9) {
        Model_ProjectRigid_800161E0(mdl, &m, D_800E7DC0_projVerts);
        Model_Draw_80017CF4((UnkEC410Entry *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, mdl);
    } else {
        Model_ProjectRigid_800161E0(mdl, &m, D_800E7DC0_projVerts);
        for (i = 0; i < 6; i++) {
            func_8002FB20(&D_800E9D20_boneMats[j[i].bone]);
            func_8002FB50(&D_800E9D20_boneMats[j[i].bone]);
            func_80031350(&j[i].point, &D_800E7DC0_projVerts[j[i].vert * 2], &flag, &flag);
        }
        Model_Draw_80017CF4((UnkEC410Entry *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, mdl);
    }
}
