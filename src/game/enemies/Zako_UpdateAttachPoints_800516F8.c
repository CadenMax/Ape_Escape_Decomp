#include "ctx.h"
#include "zako.h"

typedef struct UnkA {
    s8 pad0[8];
    s16 bone;
    s16 vertex;
} UnkA;

extern void Zako_GetBonePoint_80051640(Zako *, s32, s32, UnkA *);

void Zako_UpdateAttachPoints_800516F8(Zako *z) {
    s32 i;
    UnkA *p;

    for (i = 0; i < 2; i++) {
        p = ((UnkA **)&z->attach0)[i];
        if (p == 0) {
            break;
        }

        Zako_GetBonePoint_80051640(z, p->bone, p->vertex, p);
    }
}
