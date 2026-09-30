#include "ctx.h"
#include "zako.h"

typedef struct UnkA {
    s8 pad0[8];
    s16 unk8;
    s16 unkA;
} UnkA;

extern void Zako_GetBonePoint_80051640(Zako *, s32, s32, UnkA *);

void Zako_UpdateAttachPoints_800516F8(Zako *arg0) {
    s32 i;
    UnkA *p;

    for (i = 0; i < 2; i++) {
        p = ((UnkA **)&arg0->attach0)[i];
        if (p == 0) {
            break;
        }
        Zako_GetBonePoint_80051640(arg0, p->unk8, p->unkA, p);
    }
}
