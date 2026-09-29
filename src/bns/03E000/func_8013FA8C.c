#include "ctx.h"

typedef struct Entity {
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
    u16 unk18;
    s16 unk1A[15];
} Entity;

typedef struct Node32 {
    s16 unk00[11];
    s16 unk16;
    s16 unk18[4];
} Node32;

typedef struct Pair {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
} Pair;

typedef struct Blob {
    u8 unk00[0x8214];
    Entity *unk8214;
} Blob;

extern Blob D_800EC410;
extern Node32 *D_800B4E24;

extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void func_8006AAC0(Entity *, s32, s32);

s32 func_8013FA8C(Pair *arg0) {
    s16 idx;
    Entity *a;
    Entity *b;
    s32 dx;
    s32 dy;
    s32 dz;

    idx = arg0->unk0A;
    if (idx >= 0 &&
        (a = D_800EC410.unk8214 + arg0->unk04,
         b = D_800EC410.unk8214 + idx,
         arg0->unk02 == 0)) {
        dx = b->unk00 - a->unk00;
        if (((dx < 0) ? -dx : dx) >= a->unk06) {
            return 0;
        }

        dy = b->unk04 - a->unk04;
        if (((dy < 0) ? -dy : dy) >= a->unk0A) {
            return 0;
        }

        dz = b->unk02 - a->unk02;
        if (((dz < 0) ? -dz : dz) >= a->unk08 + 0x80) {
            return 0;
        }

        arg0->unk02 = 1;
        Camera_Shake_80048A20(0);
        Pad_Vibrate_8001418C(0, 1, 3);

        a->unk18 |= 0x8000;
        if (a->unk0E >= 0) {
            D_800B4E24[a->unk0E].unk16 = 0;
        }
        func_8006AAC0(a, a->unk0E, 1);

        b->unk18 |= 0x8000;
        if (b->unk0E >= 0) {
            D_800B4E24[b->unk0E].unk16 = 0;
        }
        func_8006AAC0(b, b->unk0E, 1);
    }

    return 0;
}
