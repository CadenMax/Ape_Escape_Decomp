#include "ctx.h"
#include "camera.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec8;

typedef struct {
    char pad0[0x10];
    s32 unk10;
    s32 unk14;
    char pad18[0x28];
    s32 unk40;
    s32 unk44;
    char pad48[0x2C];
    s32 unk74;
    s32 unk78;
} ScratchStruct;

#define SCRATCH ((ScratchStruct *)0x1F800000)

extern void func_800A3820(void *, s32, s32);
extern void func_80030200(Vec8 *, Vec8 *);

// scratch +0x78 = -(focusDir . unit(eye->focus)) and +0x74 = their cross product (returned): how far the focus faces toward / across the camera; callers Camera_StartRecenter, Camera_TrackFocus, Camera_FollowBoat_8004B61C
s32 Camera_FocusFacing_80047380(CameraActor *arg0) {
    Vec8 sp10;
    Vec8 sp18;
    s32 p0;
    s32 p1;

    func_800A3820(&sp18, 0, 8);
    sp18.unk0 = SCRATCH->unk10 - arg0->eye.vx;
    sp18.unk4 = SCRATCH->unk14 - arg0->eye.vz;
    sp10 = sp18;
    func_80030200(&sp10, &sp10);
    p0 = (s16)SCRATCH->unk40 * sp10.unk0;
    p1 = (s16)SCRATCH->unk44 * sp10.unk4;
    SCRATCH->unk78 = -(p0 + p1) / 4096;
    SCRATCH->unk74 = (((s16)SCRATCH->unk40 * sp10.unk4) - ((s16)SCRATCH->unk44 * sp10.unk0)) / 4096;
    return SCRATCH->unk74;
}
