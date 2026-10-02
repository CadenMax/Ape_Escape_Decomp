#include "ctx.h"

typedef struct UnkArg8006D01C {
    u8 unk0[0x14];
    u16 transX;                         // MATRIX translation (low half of t[])
    u16 unk16;
    u16 transY;                         // MATRIX translation (low half of t[])
    u16 unk1A;
    u16 transZ;                         // MATRIX translation (low half of t[])
} UnkArg8006D01C;

typedef struct UnkD_800BAE50 {
    u16 vx;                             // emitter position (Emitter.pos)
    u16 vy;                             // emitter position (Emitter.pos)
    u16 vz;                             // emitter position (Emitter.pos)
} UnkD_800BAE50;

extern UnkD_800BAE50 D_800BAE50_rcSignalEmitter;
extern u8 *D_800EC19C_rcRemoteVerts;

extern void func_800300D0(UnkArg8006D01C *, u8 *, UnkD_800BAE50 *);

// D_800BAE50_rcSignalEmitter = the matrix arg applied to a vector from D_800EC19C_rcRemoteVerts + 0x60, plus the matrix translation. Called by the gadget-7 (RC car) draw RCCar_DrawRemote_80099D24.
void RCCar_SetSignalOrigin_8006D01C(UnkArg8006D01C *mat) {
    func_800300D0(mat, D_800EC19C_rcRemoteVerts + 0x60, &D_800BAE50_rcSignalEmitter);
    D_800BAE50_rcSignalEmitter.vx = D_800BAE50_rcSignalEmitter.vx + mat->transX;
    D_800BAE50_rcSignalEmitter.vy = D_800BAE50_rcSignalEmitter.vy + mat->transY;
    D_800BAE50_rcSignalEmitter.vz = D_800BAE50_rcSignalEmitter.vz + mat->transZ;
}
