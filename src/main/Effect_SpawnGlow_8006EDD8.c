#include "ctx.h"

typedef struct Unk8Bytes {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
} Unk8Bytes;

typedef struct UnkF50D0 {
    Unk8Bytes unk0;
    s16 unk8;
    s8 unkA;
    s8 unkB;
    s16 unkC;
    s16 unkE;
} UnkF50D0;

extern u8 D_800B1C54;
extern UnkF50D0 D_800F50D0[];

// // Starts a glow in the next D_800F50D0 slot (shape arg1, radius target arg2 or shrinking from -arg2, delay arg3), drawn by func_8006E614. Composite effect command 0x33 and many bursts.
void Effect_SpawnGlow_8006EDD8(Unk8Bytes *arg0, s32 arg1, s32 arg2, s32 arg3) {
    UnkF50D0 *p;
    UnkF50D0 *q;
    s32 val;

    D_800F50D0[D_800B1C54].unkA = 0xF;
    p = &D_800F50D0[D_800B1C54];
    p->unkB = arg3;
    p->unk8 = arg1;
    D_800F50D0[D_800B1C54].unk0 = *arg0;
    if (arg2 >= 0) {
        val = arg2 >> 2;
        q = &D_800F50D0[D_800B1C54];
        q->unkE = arg2;
        q->unkC = val;
    } else {
        val = -arg2;
        q = &D_800F50D0[D_800B1C54];
        q->unkE = 0;
        q->unkC = val;
    }
    D_800B1C54 = (D_800B1C54 + 1) % 8;
}
