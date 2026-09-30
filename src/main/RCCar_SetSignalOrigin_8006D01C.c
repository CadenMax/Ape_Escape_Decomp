#include "ctx.h"

typedef struct UnkArg8006D01C {
    u8 unk0[0x14];
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
} UnkArg8006D01C;

typedef struct UnkD_800BAE50 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} UnkD_800BAE50;

extern UnkD_800BAE50 D_800BAE50_rcSignalEmitter;
extern u8 *D_800EC19C;

extern void func_800300D0(UnkArg8006D01C *, u8 *, UnkD_800BAE50 *);

// D_800BAE50_rcSignalEmitter = the matrix arg applied to a vector from D_800EC19C + 0x60, plus the matrix translation. Called by the gadget-7 (RC car) draw RCCar_DrawRemote_80099D24.
void RCCar_SetSignalOrigin_8006D01C(UnkArg8006D01C *arg0) {
    func_800300D0(arg0, D_800EC19C + 0x60, &D_800BAE50_rcSignalEmitter);
    D_800BAE50_rcSignalEmitter.unk0 = D_800BAE50_rcSignalEmitter.unk0 + arg0->unk14;
    D_800BAE50_rcSignalEmitter.unk2 = D_800BAE50_rcSignalEmitter.unk2 + arg0->unk18;
    D_800BAE50_rcSignalEmitter.unk4 = D_800BAE50_rcSignalEmitter.unk4 + arg0->unk1C;
}
