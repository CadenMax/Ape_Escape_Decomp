#include "ctx.h"

typedef struct EntA {
    u8 unk00[0x18];
    u16 unk18;
    u8 unk1A[0x1E];
} EntA;

typedef struct EntB {
    s16 unk00;
    s16 unk02;
    u8 unk04[0x14];
} EntB;

typedef struct Actor {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Actor;

typedef struct Blob {
    u8 pad0[0x8214];
    EntA *unk8214;
    u8 pad1[0x10];
    EntB *unk8228;
} Blob;

extern Blob D_800EC410;

s32 func_8013DF6C(Actor *arg0) {
    EntA *temp;
    EntB *temp2;

    temp = &D_800EC410.unk8214[arg0->unk04];
    temp2 = &D_800EC410.unk8228[arg0->unk08];
    if (temp2->unk02 == 2) {
        arg0->unk02 = 1;
        temp->unk18 = (temp->unk18 & 0xFFF0) | 2;
    } else {
        arg0->unk02 = 0;
        temp->unk18 = (temp->unk18 & 0xFFF0) | 1;
    }
    arg0->unk16 = -1;
    arg0->unk06 = 0;
    return 0;
}
