#include "ctx.h"

typedef struct {
    u8 type;
    u8 pad1[0xAF];
} Actor;

typedef struct {
    u8 pad0[0x2C];
    s16 unk2C;
} Thing;

typedef struct {
    Thing *thing;
    u8 pad4[4];
    SVECTOR delta;
} Unk800E6998;

typedef struct {
    u8 pad0[0x3E];
    u8 unk3E;
    u8 pad3F[0x47 - 0x3F];
    u8 unk47;
} Unk800E6990;

extern Unk800E6990 D_800E6990_cameraCtl;
extern SVECTOR D_800E69A0;
extern Actor *D_800B4E00_cameras;
extern SVECTOR D_800F4670_cameraEye[2];
extern u8 D_800E7980_viewMatrix[];
extern u8 D_800EC3F0[];

extern void func_80047DC4(void);
extern void func_8004BF40(void);
extern void func_80046E08(void);
extern void CameraScript_Run_8004C338(Actor *);
extern void func_8004CA90(Actor *);
extern void func_800482E0(Actor *);
extern void func_80048474(Actor *);
extern void func_8004877C(Actor *);
extern void func_80048010(void);
extern void Camera_UpdateShake_80048BDC(void);
extern void func_8004D7C0(void);
extern void func_8004D42C(void);
extern void func_8004CED4(void);
extern void Camera_LookAt_80046690(SVECTOR *, SVECTOR *, void *, void *, s32);
extern void func_80046A98(void);

// Per-frame camera update (Game_InGame). D_800B4E00_cameras holds 12 camera
// actors: types 4 and 5 run camera scripts (CameraScript_Run, event cameras),
// type 1 goes to func_800482E0, type 2 to func_80048474 (handles the shoulder
// buttons; Slingshot / radar aware), type 3 to func_8004877C. It then produces the
// final D_800F4670_cameraEye / D_800F4678_cameraAt.
void Camera_Update_80047BF0(void) {
    Actor *p;
    s32 i;
    s16 dx, dy, dz;
    SVECTOR *p0;
    s16 t;
    SVECTOR *p1;

    func_80047DC4();
    if (D_800E6990_cameraCtl.unk3E == 0) {
        func_8004BF40();
    }
    func_80046E08();
    i = 11;
    p = D_800B4E00_cameras;
    D_800E6990_cameraCtl.unk47 = 0;
    for (; i >= 0; i--, p++) {
        if ((u32)(p->type - 4) < 2) {
            CameraScript_Run_8004C338(p);
            func_8004CA90(p);
        }
    }
    i = 11;
    p = D_800B4E00_cameras;
    for (; i >= 0; i--, p++) {
        if (p->type != 0) {
            switch (p->type) {
            default:
            case 1:
                func_800482E0(p);
                break;
            case 2:
                func_80048474(p);
                break;
            case 3:
                func_8004877C(p);
                break;
            case 4:
            case 5:
                break;
            }
        }
    }
    func_80048010();
    Camera_UpdateShake_80048BDC();
    func_8004D7C0();
    func_8004D42C();
    func_8004CED4();
    p0 = &D_800F4670_cameraEye[0];
    p1 = &D_800F4670_cameraEye[1];
    t = p0->vx;
    dx = D_800E69A0.vx;
    dy = D_800E69A0.vy;
    dz = D_800E69A0.vz;
    D_800E69A0.vx = 0;
    D_800E69A0.vy = 0;
    D_800E69A0.vz = 0;
    p0->vx = t + dx;
    p0->vy += dy;
    p0->vz += dz;
    p1->vx += dx;
    p1->vy += dy;
    p1->vz += dz;
    Camera_LookAt_80046690(p0, p1, D_800E7980_viewMatrix, D_800EC3F0, (*(Thing **)((u8 *)&D_800E69A0 - 8))->unk2C);
    func_80046A98();
}
