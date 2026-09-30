#include "ctx.h"
#include "player.h"

typedef struct Pt8 {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} Pt8;

typedef struct Ent {
    u8 pad0[0x24];
    u16 x;
    u16 pad24;
    u16 y;
    u16 pad28;
    u16 z;
    u8 pad2E[0x8C - 0x2E];
    u16 unk8C;
    u8 unk8E;
    u8 unk8F;
    Pt8 *unk90;
} Ent;

extern Player D_800EC2A0_player;
extern void func_80030200(SVECTOR *, SVECTOR *);

s32 ZakoAI_Type6C_PickPathPoint_8013E494(Ent *arg0, s32 arg1) {
    SVECTOR sp10;
    SVECTOR sp18;
    SVECTOR sp20;
    s32 d1;
    s32 d2;
    u16 count;
    s32 idx;
    Pt8 *pts;
    Pt8 *next;
    Pt8 *prev;

    if (arg0->unk8E == 0) {
        return 1;
    }
    count = arg0->unk8C;
    idx = arg0->unk8E;
    if (idx == count - 1) {
        return count - 2;
    }
    pts = arg0->unk90;
    sp10.vx = D_800EC2A0_player.posX - arg0->x;
    sp10.vy = D_800EC2A0_player.posY - arg0->y;
    sp10.vz = D_800EC2A0_player.posZ - arg0->z;
    next = &pts[idx + 1];
    sp18.vx = next->x - arg0->x;
    sp18.vy = next->y - arg0->y;
    sp18.vz = next->z - arg0->z;
    prev = &pts[idx - 1];
    sp20.vx = prev->x - arg0->x;
    sp20.vy = prev->y - arg0->y;
    sp20.vz = prev->z - arg0->z;
    func_80030200(&sp10, &sp10);
    func_80030200(&sp18, &sp18);
    func_80030200(&sp20, &sp20);
    d1 = ((sp10.vx * sp18.vx) + (sp10.vz * sp18.vz)) / 4096;
    d2 = ((sp10.vx * sp20.vx) + (sp10.vz * sp20.vz)) / 4096;
    if (arg1 != 0) {
        if (d2 < d1) {
            return arg0->unk8E - 1;
        }
        return arg0->unk8E + 1;
    }
    if (d2 < d1) {
        return arg0->unk8E + 1;
    }
    return arg0->unk8E - 1;
}
