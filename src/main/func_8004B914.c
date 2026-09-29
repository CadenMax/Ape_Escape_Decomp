#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec4s;

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Unk800EC2A0;

typedef struct {
    u8 pad0[0xA4];
    s16 unkA4;
    u16 unkA6;
} Unk8004B914;

extern Unk800EC2A0 D_800EC2A0_player;
extern Vec4s D_800E6980;
extern void func_8004B8A0(Unk8004B914 *, s32, SVECTOR *);

void func_8004B914(Unk8004B914 *arg0, s32 arg1, Vec4s *arg2) {
    SVECTOR sp10;

    switch (arg1) {
    case 0:
        arg2->x = D_800EC2A0_player.unk24;
        arg2->y = D_800EC2A0_player.unk28 - 0x80;
        arg2->z = D_800EC2A0_player.unk2C;
        func_8004B8A0(arg0, 0, &sp10);
        arg2->x += (sp10.vx * arg0->unkA4) >> 12;
        arg2->z += (sp10.vz * arg0->unkA4) >> 12;
        arg2->y += arg0->unkA6;
        break;
    case 1:
        break;
    case 2:
        *arg2 = D_800E6980;
        break;
    }
}
