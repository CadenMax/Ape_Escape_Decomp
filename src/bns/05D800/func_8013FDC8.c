#include "ctx.h"

typedef struct Actor {
    char pad0[0x2];
    s16 unk2;
    s16 unk4;
    char pad6[0x6];
    s16 unkC;
} Actor;

typedef struct Entity {
    char pad0[0xE];
    s16 unkE;
    char pad10[0x8];
    u16 unk18;
    char pad1A[0x1E];
} Entity;

typedef struct Thing {
    char pad0[0x2];
    s16 unk2;
    char pad4[0x14];
} Thing;

typedef struct Slot {
    char pad0[0x16];
    s16 unk16;
    char pad18[0x8];
} Slot;

typedef struct Globals {
    char pad0[0x8214];
    Entity *unk8214;
    char pad8218[0x10];
    Thing *unk8228;
} Globals;

extern Globals D_800EC410;
extern Slot *D_800B4E24;

extern void Pad_Vibrate_8001418C(s32, s32, s32, Actor *);
extern void func_8006AAC0(Entity *, s16, s32);
extern void Camera_Shake_80048A20(s32);

s32 func_8013FDC8(Actor *arg0) {
    Entity *e;
    Thing *t;
    s16 idx;

    if (arg0->unk2 == 0) {
        t = D_800EC410.unk8228 + arg0->unkC;
        if (t->unk2 == 1) {
            e = &D_800EC410.unk8214[arg0->unk4];
            e->unk18 |= 0x8000;
            arg0->unk2 = 2;
            Pad_Vibrate_8001418C(0, 1, 3, arg0);
            idx = e->unkE;
            if (idx >= 0) {
                D_800B4E24[idx].unk16 = 0;
                func_8006AAC0(e, e->unkE, 1);
                Camera_Shake_80048A20(0);
            }
        }
    }
    return 0;
}
