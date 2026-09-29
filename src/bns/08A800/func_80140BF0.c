#include "ctx.h"

typedef struct Obj {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Obj;

typedef struct Player {
    u8 pad0[0x2C];
    s32 unk2C;
    u8 pad30[0x8];
    s32 unk38;
} Player;

typedef struct Shake {
    s16 amp;
    u8 time;
} Shake;

extern u16 D_800AE9D0;
extern u8 D_80143718[];
extern Player D_800EC2A0_player;
extern Shake D_80143EF8;
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, u8 *, s32);

void func_80140BF0(Obj *o, s32 n, s32 flag) {
    SVECTOR v;
    s32 i;

    if (n >= 4) {
        n = 3;
    }
    if (flag != 0) {
        for (i = -0x400; i <= 0x400; i += 0x800) {
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            v.vx = o->unk24 + i + ((D_800AE9D0 >> 8) - 0x80) * 3;
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            v.vy = o->unk28 - ((u32)(D_800AE9D0 >> 8) * 2 + 0x100);
            v.vz = o->unk2C;
            Effect_SpawnFrom_8006974C(n + 0xCA, &v, D_80143718, 0);
        }
    }
    if (0xA8C - (n << 9) < D_800EC2A0_player.unk2C) {
        D_80143EF8.amp = n * 16 + 0x50;
        D_80143EF8.time = 10;
    }
    if (D_80143EF8.time != 0) {
        D_80143EF8.time--;
        D_800EC2A0_player.unk38 = -D_80143EF8.amp;
        D_80143EF8.amp = D_80143EF8.amp * 3 / 4;
    }
}
