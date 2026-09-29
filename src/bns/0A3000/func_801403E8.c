#include "ctx.h"

typedef struct Actor {
    u8 unk00[0x94];
    u16 unk94;
    u16 unk96;
    u16 unk98;
    u8 unk9A[0x2F];
    u8 unkC9;
} Actor;

typedef struct Unk80140380 {
    s32 unk00;
    s32 unk04;
} Unk80140380;

extern u16 D_800AE9D0;
extern void func_80140380(Actor *, Unk80140380 *, s32);
extern void func_80140274(Unk80140380 *, SVECTOR *);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8006E614(void *, s32, s32, s32);

void func_801403E8(Actor *arg0) {
    SVECTOR sp10;
    Unk80140380 sp18;
    u8 c;

    c = arg0->unkC9;
    if (c >= 0x41) {
        if ((c & 3) == 0) {
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            sp10.vx = arg0->unk94 + ((D_800AE9D0 >> 8) - 0x80) * 2;
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            sp10.vy = arg0->unk96 - ((D_800AE9D0 >> 8) - 0x80) * 2;
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            sp10.vz = arg0->unk98 + ((D_800AE9D0 >> 8) - 0x80) * 2;
            func_80140380(arg0, &sp18, 0x72);
            func_80140274(&sp18, &sp10);
        }
        if (arg0->unkC9 >= 0x4B) {
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            if (((D_800AE9D0 >> 8) & 3) == 0) {
                Obj_PlaySE_80055424(arg0, 0x5B);
            }
        }
    } else {
        u8 d;

        d = 0x40 - c;
        if (c == 0x40) {
            Obj_PlaySE_80055424(arg0, 0x8E);
        }
        func_8006E614(&arg0->unk94, arg0->unkC9 * 24, 4, (d << 16) | (d << 8) | d);
        arg0->unkC9 = arg0->unkC9 * 3 / 4;
    }
}
