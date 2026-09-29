#include "ctx.h"

typedef struct Zone {
    s32 type;
    s32 x;
    s32 y;
    s32 z;
    u32 r;
    s32 hx;
    s32 hy;
    s32 hz;
    s32 unk20;
    s32 unk24;
} Zone;

typedef struct UnkEC410 {
    u8 pad0[0x8128];
    u16 unk8128;
    u8 pad812A[4];
    u16 unk812E;
    u8 pad8130[2];
    u16 unk8132;
    u8 pad8134[0x8240 - 0x8134];
    Zone *unk8240;
    u8 pad8244[0x8294 - 0x8244];
    s32 unk8294;
} UnkEC410;

typedef struct Player {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
} Player;

extern UnkEC410 D_800EC410;
extern Player D_800EC2A0_player;

extern void Game_Transition_8005D130(s32, s32, s32);
extern u32 func_80046638(s32, s32, s32);

#define ABSDIFF(a, b) (((a) - (b)) < 0 ? ((b) - (a)) : ((a) - (b)))

s32 func_80010D80(s32 arg0) {
    Zone *z;
    Zone *zones;
    s32 i;
    u32 d;
    s32 zx, zy, zz;

    if (D_800EC410.unk8240 == 0) {
        return -1;
    }
    if (D_800EC410.unk8128 == 0x24) {
        return -1;
    }
    zones = D_800EC410.unk8240;
    for (i = 0; i < D_800EC410.unk8294; i++) {
        z = zones + i;
        if (arg0 == 0) {
            if (z->type == 2 && D_800EC410.unk8128 == 0x11) {
                if (ABSDIFF(D_800EC2A0_player.x, z->x) < z->hx && ABSDIFF(D_800EC2A0_player.y, z->y) < z->hy &&
                    ABSDIFF(D_800EC2A0_player.z, z->z) < z->hz) {
                    Game_Transition_8005D130(0x16, D_800EC410.unk812E, D_800EC410.unk8132);
                    return -1;
                }
            } else {
                zx = z->x;
                zy = z->y;
                zz = z->z;
                d = func_80046638(D_800EC2A0_player.x - zx, D_800EC2A0_player.y - zy, D_800EC2A0_player.z - zz);
            }
            if (d < z->r) {
                return (z->unk20 << 8) | z->unk24;
            }
        } else if (z->type == 0) {
            zx = z->x;
                zy = z->y;
                zz = z->z;
                d = func_80046638(D_800EC2A0_player.x - zx, D_800EC2A0_player.y - zy, D_800EC2A0_player.z - zz);
            if (d < z->hx) {
                return (z->unk20 << 8) | z->unk24;
            }
        } else if (z->type == 3) {
            return -1;
        } else if (ABSDIFF(D_800EC2A0_player.x, z->x) < z->hx && ABSDIFF(D_800EC2A0_player.y, z->y) < z->hy &&
                   ABSDIFF(D_800EC2A0_player.z, z->z) < z->hz) {
            if (z->type == 4) {
                Game_Transition_8005D130(0x1B, D_800EC410.unk812E, D_800EC410.unk8132);
                return -1;
            }
            return (z->unk20 << 8) | z->unk24;
        }
    }
    z = zones;
    return -1;
}
