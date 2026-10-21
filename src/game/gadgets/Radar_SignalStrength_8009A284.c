#include "ctx.h"
#include "player.h"
#include "monkey.h"
#include "game.h"
#include "gadget.h"

typedef struct Obj {
    u8 pad0[4];
    u16 x;                              // trigger zone x (low half)
    u8 pad6[6];
    u16 z;                              // trigger zone z (low half)
    u8 padE[0x20 - 0xE];
    s32 room;                           // trigger zone destination room
    u8 pad24[4];
} Obj;

extern Monkey D_800E55C0_monkeys[];
extern Player D_800EC2A0_player;
extern Gadgets D_800F51E0_gadgets;
extern Game D_800EC410_game;
extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 Math_Sqrt_800465A4(s32);
extern u8 *Room_MonkeyStates_80097F68(s32, s32 *);

s32 Radar_SignalStrength_8009A284(void) {
    SVECTOR v;
    s32 n;
    Monkey *m;
    Obj *o;
    Obj *list;
    u8 *p;
    s32 total;
    s32 cnt;
    s32 best;
    s32 i;
    s32 j;
    s32 k;
    s32 d;
    s32 dot;
    s32 w;

    total = 0;
    cnt = 0;
    best = 0;

    for (i = 0; i < 8; i++) {
        m = &D_800E55C0_monkeys[i];
        if ((u32)(m->state - 2) < 2 || m->state == 0) {
            continue;
        }

        v.vx = m->posX - D_800EC2A0_player.posX + ((s16)D_800EC2A0_player.dir.vx >> 5);
        v.vy = 0;
        v.vz = m->posZ - D_800EC2A0_player.posZ + ((s16)D_800EC2A0_player.dir.vz >> 5);
        d = Math_Sqrt_800465A4(VectorNormalSS(&v, &v));
        dot = (v.vx * D_800F51E0_gadgets.u.radar.dir.vx + v.vz * D_800F51E0_gadgets.u.radar.dir.vz) >> 12;
        cnt++;

        if (dot < 0xDDC) {
            continue;
        }

        if (d > 0x200) {
            dot -= 0xDDB;
            dot = (dot << 12) / (d * 0x225 / 4 + 1) + 2;
        } else {
            dot = 0x1000 / (d / 4 + 1) + 2;
        }

        total += dot;

        if (best < dot) {
            best = dot;
            D_800F51E0_gadgets.u.radar.hasTarget = 1;
            D_800F51E0_gadgets.u.radar.target = m;
        }
    }

    if (cnt == 0) {
        list = D_800EC410_game.triggerZones;

        for (i = 0; i < D_800EC410_game.triggerZoneCount; i++) {
            o = &list[i];
            p = Room_MonkeyStates_80097F68(o->room, &n);
            if (p == 0) {
                break;
            }

            k = 0;

            for (j = 0; j < 8; j++) {
                if ((u32)(p[j] - 2) < 2) {
                    k++;
                }
            }

            if (k < n) {
                v.vx = o->x - D_800EC2A0_player.posX;
                v.vy = 0;
                v.vz = o->z - D_800EC2A0_player.posZ;
                // d is not used here (same as the block above); dropping the
                // assignment changes the register allocation; needed for the byte match
                d = Math_Sqrt_800465A4(VectorNormalSS(&v, &v));
                dot = (v.vx * D_800F51E0_gadgets.u.radar.dir.vx + v.vz * D_800F51E0_gadgets.u.radar.dir.vz) >> 12;
                if (dot >= 0xDDC) {
                    total = 1;
                }
            }
        }
    }

    if (total > 0x20) {
        total = 0x20;
    }

    return total;
}
