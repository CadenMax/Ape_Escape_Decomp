#include "ctx.h"

typedef struct Obj {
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
    u16 unk18;
    s16 unk1A;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
} Obj;

typedef struct Thing {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Thing;

typedef struct Node {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8[4];
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Node;

typedef struct Slot {
    u8 pad0[0x16];
    s16 unk16;
    s16 unk18;
    s32 unk1C;
} Slot;

typedef struct Globals {
    u8 pad0[0x8214];
    Obj *unk8214;
    u8 pad1[0x10];
    Thing *unk8228;
} Globals;

extern Globals D_800EC410;
extern Slot *D_800B4E24;

s32 func_8013FC2C(Node *arg0) {
    Obj *obj;
    Obj *obj2;
    Thing *thing;
    s16 tmp;
    s32 i;

    obj = &D_800EC410.unk8214[arg0->unk4];
    if (arg0->unk8[0] == 0) {
        arg0->unk2 = 0;
        arg0->unk6 = 0;
    } else {
        arg0->unk2 = 2;
        tmp = obj->unkE;
        if (tmp >= 0) {
            D_800B4E24[tmp].unk16 = 0;
        }
        obj->unk18 |= 0x8000;
        for (i = 1; i < 4; i++) {
            tmp = arg0->unk8[i];
            if (tmp >= 0) {
                obj2 = &D_800EC410.unk8214[tmp];
                obj2->unk18 = (obj2->unk18 & 0xFFF0) | 1;
            }
        }
        tmp = arg0->unk14;
        if (tmp >= 0) {
            thing = &D_800EC410.unk8228[tmp];
            thing->unkA = 0;
        }
    }
    return 0;
}
