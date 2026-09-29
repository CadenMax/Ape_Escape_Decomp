#include "ctx.h"

typedef struct {
    u8 pad[0x60];
    SVECTOR vector;
} State;

extern State D_800EC2A0_player;

void func_8004B8A0(s32 unused, s32 mode, SVECTOR *out) {
    switch (mode) {
    case 0:
        *out = D_800EC2A0_player.vector;
        break;
    case 1:
        out->vx = 0;
        out->vy = 0;
        out->vz = 0;
        break;
    case 2:
        out->vx = 0;
        out->vy = 0;
        out->vz = 0;
        break;
    }
}
