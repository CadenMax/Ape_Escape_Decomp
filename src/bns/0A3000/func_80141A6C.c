#include "ctx.h"

typedef struct Bone {
    u8 pad0[0x16];
    u16 unk16;
    u8 pad18[0x8];
} Bone;

typedef struct Entity {
    u8 pad0[0xE];
    s16 unkE;
    u8 pad10[0x8];
    u16 unk18;
    u8 pad1A[0x1E];
} Entity;

typedef struct Thing {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x14];
} Thing;

typedef struct Ctrl {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Ctrl;

typedef struct Globals {
    u8 pad0[0x8214];
    Entity *unk8214;
    u8 pad8218[0x10];
    Thing *unk8228;
} Globals;

extern Globals D_800EC410;
extern Bone *D_800B4E24;

s32 func_80141A6C(Ctrl *arg0) {
    s32 temp_a0;
    s32 temp_a2;
    s32 temp_v1;
    Entity *temp_a1;
    Thing *thing;

    temp_a1 = D_800EC410.unk8214 + arg0->unk4;
    temp_a0 = temp_a1->unkE;
    temp_a1->unk18 = (temp_a1->unk18 & 0xFFF0) | 1;
    if (temp_a0 >= 0) {
        D_800B4E24[temp_a0].unk16 = 0;
    }
    temp_v1 = arg0->unkA;
    arg0->unk6 = 0;
    if (temp_v1 >= 0) {
        thing = D_800EC410.unk8228 + temp_v1;
        temp_a2 = thing->unk2;
        if (temp_a2 == 1) {
            temp_a0 = temp_a1->unkE;
            if (temp_a0 >= 0) {
                D_800B4E24[temp_a0].unk16 = 0xFFFF;
            }
            temp_a1->unk18 = (temp_a1->unk18 & 0xFFF0) | 2;
            arg0->unk2 = temp_a2;
            return 0;
        }
    }
    arg0->unk2 = 0;
    arg0->unk16 = -1;
    return 0;
}
