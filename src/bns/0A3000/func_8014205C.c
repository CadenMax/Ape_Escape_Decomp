#include "ctx.h"

typedef struct Arg8014205C {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Arg8014205C;

typedef struct EntA8014205C {
    s8 unk0[0x18];
    u16 unk18;
    s8 unk1A[0x32 - 0x1A];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} EntA8014205C;

typedef struct EntB8014205C {
    s16 unk0;
    s16 unk2;
    s8 unk4[0x14];
} EntB8014205C;

typedef struct Big8014205C {
    s8 unk0[0x8100];
    s32 unk8100;
    s8 unk8104[0x8214 - 0x8104];
    EntA8014205C *unk8214;
    s8 unk8218[0x8228 - 0x8218];
    EntB8014205C *unk8228;
} Big8014205C;

extern Big8014205C D_800EC410;
extern void EventCam_Start_8004D3BC(s32, Arg8014205C *, s32);

s32 func_8014205C(Arg8014205C *arg0) {
    EntA8014205C *ent;
    EntB8014205C *ent2;
    int temp;

    ent = &D_800EC410.unk8214[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        ent2 = &D_800EC410.unk8228[arg0->unk8];
        temp = ent2->unk2;
        if (temp == 1) {
            arg0->unk2 = temp;
            ent->unk18 = (ent->unk18 & 0xFFF0) | 2;
            EventCam_Start_8004D3BC(0, arg0, 1);
            D_800EC410.unk8100 = 7;
        }
        break;
    case 1:
        if (ent->unk32 >= arg0->unkC * 2) {
            ent->unk18 = (ent->unk18 & 0xFFF0) | 1;
            arg0->unk2 = 2;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
