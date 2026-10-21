#include "ctx.h"
#include "gte_extra.h"

typedef struct {
    u16 vertCount;                      // vertex count: the rtps loop runs this many times
    u16 unk2;
    s32 unk4;
    s32 vertOfs;                        // byte offset of the SVECTOR vertex array from the model start
} Mdl;

extern void SetGeomScreen(s32);
extern void SetGeomOffset(s32, s32);
extern void SetRotMatrix(void *);
extern void SetTransMatrix(void *);
extern void Boxing_DrawModelPrims_80100CC0(Mdl *, s32 *, s16 *, s32);

// No caller. Like Boxing_DrawModel_80104818 but with no depth bias: every vertex gets Z 0, so the whole model goes into one OT slot.
void Boxing_DrawModelFlat_80104930(Mdl *m, void *mat, s32 ot) {
    s32 buf[0x200];
    SVECTOR *v;
    s32 *out;
    s16 *z;
    s16 n;

    SetGeomScreen(0x800);
    SetGeomOffset(0xA0, 0x80);
    SetRotMatrix(mat);
    SetTransMatrix(mat);
    out = buf - 1;
    z = (s16 *)0x1F7FFFFE;
    v = (SVECTOR *)((u8 *)m + m->vertOfs);
    n = m->vertCount;
    gte_ldv0(v);

    while (n != 0) {
        gte_rtps_b();
        v++;
        out++;
        z++;
        n--;
        gte_ldv0(v);
        gte_stsxy(out);
        *z = 0;
    }

    Boxing_DrawModelPrims_80100CC0(m, buf, (s16 *)0x1F800000, ot);
}
