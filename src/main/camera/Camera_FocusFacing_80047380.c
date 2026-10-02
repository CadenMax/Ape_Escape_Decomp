#include "ctx.h"
#include "camera.h"

typedef struct {
    s16 vx;                             // SVECTOR vx (local copy of SVECTOR)
    s16 unk2;
    s16 vz;                             // SVECTOR vz
    s16 unk6;
} Vec8;

typedef struct {
    char pad0[0x10];
    s32 focusX;                         // scratchpad focus x (read as s32; low half used)
    s32 focusZ;                         // scratchpad focus z (read as s32; low half used)
    char pad18[0x28];
    s32 focusDirX;                      // scratchpad focusDir x
    s32 focusDirZ;                      // scratchpad focusDir z
    char pad48[0x2C];
    s32 focusDirCross;                  // (focusDir.vx * n.vz - focusDir.vz * n.vx) / 4096, n = unit XZ vector from the eye to the focus (Camera_FocusFacing, also its return value)
    s32 focusDirDot;                    // -(focusDir . n) / 4096, n = unit XZ vector from the eye to the focus (Camera_FocusFacing); > 0 when focusDir points back toward the eye
} ScratchStruct;

#define SCRATCH ((ScratchStruct *)0x1F800000)

extern void func_800A3820(void *, s32, s32);
extern void func_80030200(Vec8 *, Vec8 *);

// scratch +0x78 = -(focusDir . unit(eye->focus)) and +0x74 = their cross product (returned): how far the focus faces toward / across the camera; callers Camera_StartRecenter, Camera_TrackFocus, Camera_FollowBoat_8004B61C
s32 Camera_FocusFacing_80047380(CameraActor *cam) {
    Vec8 norm;
    Vec8 delta;
    s32 p0;
    s32 p1;

    func_800A3820(&delta, 0, 8);
    delta.vx = SCRATCH->focusX - cam->eye.vx;
    delta.vz = SCRATCH->focusZ - cam->eye.vz;
    norm = delta;
    func_80030200(&norm, &norm);
    p0 = (s16)SCRATCH->focusDirX * norm.vx;
    p1 = (s16)SCRATCH->focusDirZ * norm.vz;
    SCRATCH->focusDirDot = -(p0 + p1) / 4096;
    SCRATCH->focusDirCross = (((s16)SCRATCH->focusDirX * norm.vz) - ((s16)SCRATCH->focusDirZ * norm.vx)) / 4096;
    return SCRATCH->focusDirCross;
}
