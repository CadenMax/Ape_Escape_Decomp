#include "ctx.h"

typedef struct Ent {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[4];
    u16 unk10;
    u8 unk12;
    u8 pad13[5];
    u16 unk18;
    u8 pad1A[0x38 - 0x1A];
} Ent;

typedef struct Pos {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[0x34 - 0xC];
    s16 unk34;
} Pos;

typedef struct Player {
    u8 pad0[0x5E];
    u16 unk5E;
    u8 pad60[0x10];
    s32 unk70;
} Player;

typedef struct GameState {
    u8 pad0[0x8158];
    u16 unk8158;
    u8 pad815A[0x8214 - 0x815A];
    Ent *unk8214;
    u8 pad8218[0x828C - 0x8218];
    u16 unk828C;
} GameState;

extern Player D_800EC2A0_player;
extern GameState D_800EC410;
extern s32 *D_800B2194;
extern s32 func_8004FFE8(s16, s16 *, s32 *, s32 *);
extern s32 func_800500F8(s16, s16 *, s32 *, s32 *);
extern s32 func_80077518(s32, s32 *, Ent *, s32 *);
extern s32 func_8004F8A4(s32, Ent *, s32 *, s32 *);

s32 func_80079328(Pos *pos, s16 mode) {
    s32 *out = (s32 *)0x1F8000F0;
    s32 *d = (s32 *)0x1F8000FC;
    s32 *r = (s32 *)0x1F800108;
    GameState *g;
    Ent *e;
    s16 i;
    u16 f;
    s32 k;

    if (mode == 1) {
        if ((D_800EC2A0_player.unk70 & 0xF0) == 0xE0) {
            return 0;
        }
        if (D_800EC2A0_player.unk5E == 0x23 || D_800EC2A0_player.unk5E == 0x4A || D_800EC2A0_player.unk5E == 0x2D) {
            return 0;
        }
    }
    if (D_800EC410.unk8158 == 6 && mode == 1) {
        return 0;
    }
    g = &D_800EC410;
    for (i = g->unk828C - 1; i >= 0; i--) {
        e = &g->unk8214[i];
        if ((e->unk18 & 0xF) == 3) {
            continue;
        }
        if (e->unk18 & 0x8000) {
            continue;
        }
        if (e->unk12 == 9) {
            continue;
        }
        f = e->unk10;
        if ((f & 0xF000) == 0x3000) {
            k = f & 0xFF;
            if ((u32)(k - 0x46) < 4) {
                continue;
            }
            if ((u32)(k - 0x24) < 2) {
                d[0] = pos->x - e->x;
                d[1] = pos->y - e->y;
                d[2] = pos->z - e->z;
                if (func_8004FFE8(k, &e->unk6, d, r) == 0) {
                    continue;
                }
                if (pos->y < e->y - *r) {
                    continue;
                }
                if (e->y + *r < pos->y) {
                    continue;
                }
                pos->unk34 = i;
            } else if ((u32)(k - 0x53) < 2) {
                d[0] = pos->x - e->x;
                d[1] = pos->y - e->y;
                d[2] = pos->z - e->z;
                if (func_800500F8(k, &e->unk6, d, r) == 0) {
                    continue;
                }
                if (pos->y < e->y - *r) {
                    continue;
                }
                if (e->y - *r + 0x40 < pos->y) {
                    continue;
                }
                pos->unk34 = i;
            } else {
                if ((e->x - pos->x) * (e->x - pos->x) + (e->z - pos->z) * (e->z - pos->z) >= e->unk6 * e->unk6) {
                    continue;
                }
                if (pos->y < e->y - e->unk8) {
                    continue;
                }
                if (e->y < pos->y) {
                    continue;
                }
                pos->unk34 = i;
            }
        } else if ((f & 0xF000) == 0x4000) {
            if (pos->x < e->x - e->unk6 || e->x + e->unk6 < pos->x) {
                continue;
            }
            if (pos->z < e->z - e->unkA || e->z + e->unkA < pos->z) {
                continue;
            }
            if (pos->y < e->y - e->unk8 || e->y < pos->y) {
                continue;
            }
            D_800B2194[0] = pos->x;
            D_800B2194[1] = pos->y;
            D_800B2194[2] = pos->z;
            if (func_80077518(e->unk10, D_800B2194, e, out) > 0) {
                continue;
            }
            pos->unk34 = i;
        } else if ((f & 0xF000) == 0x2000) {
            if (pos->x < e->x - e->unk6 || e->x + e->unk6 < pos->x) {
                continue;
            }
            if (pos->z < e->z - e->unkA || e->z + e->unkA < pos->z) {
                continue;
            }
            if (pos->y < e->y - e->unk8 || e->y < pos->y) {
                continue;
            }
            D_800B2194[0] = pos->x;
            D_800B2194[1] = pos->y;
            D_800B2194[2] = pos->z;
            if (func_8004F8A4(e->unk10 & 0xFF, e, D_800B2194, r) == 0) {
                continue;
            }
            if (pos->y < e->y - r[1]) {
                continue;
            }
            if (e->y < pos->y) {
                continue;
            }
            pos->unk34 = i;
        } else if ((f & 0xF000) == 0) {
            if (pos->x < e->x - e->unk6 || e->x + e->unk6 < pos->x) {
                continue;
            }
            if (pos->z < e->z - e->unkA || e->z + e->unkA < pos->z) {
                continue;
            }
            if (pos->y < e->y - e->unk8) {
                continue;
            }
            if (e->y < pos->y) {
                continue;
            }
            pos->unk34 = i;
        }
    }
    return 0;
}
