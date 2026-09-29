#include "ctx.h"

typedef struct Arg0 {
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
} Arg0;

typedef struct ObjB {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10[4];
    u16 unk18;
    s16 unk1A[4];
    s16 unk22;
    s16 unk24;
    s16 unk26;
    u16 unk28;
    s16 unk2A[7];
} ObjB;

typedef struct Node {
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
} Node;

typedef struct Ent {
    s32 unk0[4];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s32 unk18;
    void *unk1C;
} Ent;

typedef struct Bss {
    u8 pad0[0x8214];
    ObjB *unk8214;
    s32 unk8218;
    s32 unk821C;
    s32 unk8220;
    s32 unk8224;
    Node *unk8228;
} Bss;

extern Bss D_800EC410;
extern Ent *D_800B4E24;

extern s16 func_800879B8(s32, s32);
extern void func_80087C0C(s32, s32, s32, ObjB *);
extern void Sound_StopSE_80088144(s32, s32);

s32 func_80140CB4(Arg0 *arg0) {
    ObjB *obj;
    Node *n;
    s32 val;
    s32 c;

    val = 0;
    obj = &D_800EC410.unk8214[arg0->unk4];
    if (arg0->unk8 >= 0) {
        n = &D_800EC410.unk8228[arg0->unk8];
        val = n->unk16;
    }
    if (arg0->unkA >= 0) {
        n = &D_800EC410.unk8228[arg0->unkA];
        val -= n->unk16;
    }
    c = arg0->unkC;
    if (val > c) {
        val = c;
    } else if (val < -c) {
        val = -c;
    }
    if (val != 0) {
        if (arg0->unk16 < 0) {
            arg0->unk16 = func_800879B8(1, 0x7F);
        } else {
            func_80087C0C(0x7F, arg0->unk16, 0x1000, obj);
        }
    } else if (arg0->unk16 >= 0) {
        Sound_StopSE_80088144(0x7F, arg0->unk16);
        arg0->unk16 = -1;
    }
    obj->unk4 = obj->unk28 - val;
    if (obj->unkE >= 0) {
        D_800B4E24[obj->unkE].unk14 = obj->unk28 - val;
    }
    return 0;
}
