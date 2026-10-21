#include "ctx.h"
#include "camera.h"

typedef struct Scratch {
    u8 pad0[0x10];
    SVECTOR a;
    SVECTOR b;
    u8 pad20[0x40 - 0x20];
    SVECTOR c;
    u8 pad48[0x68 - 0x48];
    VECTOR d;
} Scratch;

typedef struct Obj {
    u8 pad0[0x24];
    s32 px, py, pz;
    VECTOR v30;
    u8 pad40[0x46 - 0x40];
    s16 height;                         // < 0 adds 0x180 to the focus y (y grows down, so the focus is lowered)
    u8 pad48[0x60 - 0x48];
    SVECTOR rot;
} Obj;

extern Obj *D_800B4E04_radarTarget;
extern CameraCtl D_800E6990_cameraCtl;

void Camera_FocusRadarTarget_80047F00(void) {
    Scratch *sp = (Scratch *)0x1F800000;
    Obj *o = D_800B4E04_radarTarget;

    if (o != 0) {
        D_800E6990_cameraCtl.radarHeightNeg = 0;
        sp->c.vx = -o->rot.vx;
        sp->c.vy = o->rot.vy;
        sp->c.vz = -o->rot.vz;
        sp->b.vx = o->px;
        sp->b.vy = o->py;

        if (o->height < 0) {
            sp->b.vy += 0x180;
            D_800E6990_cameraCtl.radarHeightNeg = 1;
        }

        sp->b.vz = o->pz;
        sp->a.vx = sp->b.vx;
        sp->a.vy = sp->b.vy - 0x80;
        sp->a.vz = sp->b.vz;
        sp->d.vx = o->v30.vx;
        sp->d.vy = o->v30.vy;
        sp->d.vz = o->v30.vz;
    }

    D_800E6990_cameraCtl.focus = sp->a;
    D_800E6990_cameraCtl.focusDir = sp->c;
}
