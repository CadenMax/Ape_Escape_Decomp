#include "ctx.h"
#include "zako.h"

extern void func_80030200(SVECTOR *, SVECTOR *);
extern void ZakoAI_Type6B_SpawnPuff_8013EF5C(SVECTOR *, SVECTOR *, s32, s32);

void ZakoAI_Type6B_EmitPuff_8013F630(Zako *arg0) {
    SVECTOR sp10;
    SVECTOR *a = (SVECTOR *)arg0->attach0;
    SVECTOR *b = (SVECTOR *)arg0->attach1;

    sp10.vx = a->vx - b->vx;
    sp10.vy = a->vy - b->vy;
    sp10.vz = a->vz - b->vz;
    func_80030200(&sp10, &sp10);
    sp10.vx = sp10.vx / 64;
    sp10.vy = sp10.vy / 64;
    sp10.vz = sp10.vz / 64;
    if (arg0->anim == 5) {
        ZakoAI_Type6B_SpawnPuff_8013EF5C(a, &sp10, arg0->slot, 0);
    } else {
        ZakoAI_Type6B_SpawnPuff_8013EF5C(a, &sp10, arg0->slot, 1);
    }
}
