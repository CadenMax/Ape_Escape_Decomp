#include "ctx.h"

typedef struct Entity {
    s8 unk00[0xE];
    s16 unk0E;
    s8 unk10[8];
    u16 unk18;
    s8 unk1A[4];
    s16 unk1E;
    s8 unk20[0x18];
} Entity;

typedef struct Node {
    s8 unk00[0x16];
    s16 unk16;
    s8 unk18[8];
} Node;

typedef struct Arg {
    s16 unk00;
    s16 unk02;
    s16 unk04;
} Arg;

extern Entity *D_800EC410[];
extern Node *D_800B4E24;

extern s32 Pad_Vibrate_8001418C(s32, s32, s32, Arg *);
extern void func_8006AAC0(Entity *, s16, s32);
extern void Camera_Shake_80048A20(s32);

s32 func_8013F264(Arg *arg0) {
    Entity *e;
    s16 idx;

    e = D_800EC410[0x2085] + arg0->unk04;
    if (arg0->unk02 == 0 && e->unk1E >= 0 && (e->unk1E & 0x700) == 0x700) {
        e->unk18 |= 0x8000;
        arg0->unk02 = 1;
        Pad_Vibrate_8001418C(0, 1, 3, arg0);
        idx = e->unk0E;
        if (idx >= 0) {
            D_800B4E24[idx].unk16 = 0;
            func_8006AAC0(e, e->unk0E, 1);
            Camera_Shake_80048A20(0);
        }
    }
    return 0;
}
