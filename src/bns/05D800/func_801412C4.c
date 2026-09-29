#include "ctx.h"

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Arg0;

typedef struct EntA {
    s8 pad0[0xE];
    s16 unkE;
    s8 pad10[0x8];
    u16 unk18;
    s8 pad1A[0x1E];
} EntA;

typedef struct EntB {
    s16 unk0;
    s16 unk2;
    s8 pad4[0x14];
} EntB;

typedef struct EntC {
    s8 pad0[0x16];
    s16 unk16;
    s8 pad18[0x8];
} EntC;

typedef struct Blob {
    s8 pad0[0x8214];
    EntA *unk8214;
    s8 pad8218[0x10];
    EntB *unk8228;
} Blob;

extern Blob D_800EC410;
extern EntC *D_800B4E24;

extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void func_8006AAC0(EntA *, s32, s32);

s32 func_801412C4(Arg0 *arg0) {
    EntA *temp_s0;
    EntB *temp_v1;
    s32 temp_s1;

    temp_s0 = &D_800EC410.unk8214[arg0->unk4];
    if (arg0->unk2 == 0) {
        temp_v1 = &D_800EC410.unk8228[arg0->unk8];
        temp_s1 = temp_v1->unk2;
        if (temp_s1 == 1) {
            Camera_Shake_80048A20(0);
            Pad_Vibrate_8001418C(0, 1, 3);
            arg0->unk2 = temp_s1;
            temp_s0->unk18 |= 0x8000;
            if (temp_s0->unkE >= 0) {
                D_800B4E24[temp_s0->unkE].unk16 = 0;
                func_8006AAC0(temp_s0, temp_s0->unkE, 1);
            }
        }
    }
    return 0;
}
