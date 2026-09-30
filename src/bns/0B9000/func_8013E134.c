#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    s32 unk0;
    s32 unk4;
    s16 unk8;
    s16 unkA;
} Entry;

extern Entry D_8013FC50[];

extern void Matrix_FromDirXZ_80014824(void *, s32);
extern void Model_PoseBones_800157A0(Zako *, s32);
extern void Zako_GetBonePoint_80051640(Zako *, s32, s32, Entry *);

s32 func_8013E134(Zako *arg0) {
    s32 i;

    if (((arg0->flags.w >> 2) & 1) == 0) {
        Matrix_FromDirXZ_80014824(&arg0->dir, arg0->boneMats);
        Model_PoseBones_800157A0(arg0, 3);
        for (i = 4; i >= 0; i--) {
            Zako_GetBonePoint_80051640(arg0, D_8013FC50[i].unk8, D_8013FC50[i].unkA, &D_8013FC50[i]);
        }
    }
}
