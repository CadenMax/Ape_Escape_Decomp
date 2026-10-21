#include "ctx.h"
#include "gte_extra.h"

// rtps, then the previous vertex's SZ3 (+ bias)
// stored as a u16 if it is in 0..0xFFB, else 0 (the large case loads 0x0FFC0000, low half 0) -- hand-written with $t4/$t5 scratch
#define gte_rtps_zst( r0, r1 ) __asm__ volatile (             \
        ".set noreorder;"                                  \
        "mfc2   $12, $19;"                                    \
        "nop;"                                                \
        "add    $12, $12, %1;"                                \
        "cop2 0x00180001;"                                         \
        "sltiu  $13, $12, 0xFFC;"                             \
        "bnez   $13, 1f;"                                     \
        "nop;"                                                \
        "slti   $13, $12, 0;"                                 \
        "addu   $12, $0, $0;"                                 \
        "bnez   $13, 1f;"                                     \
        "nop;"                                                \
        "lui    $12, 0xFFC;"                                  \
        "1:;"                                                 \
        "sh     $12, 0(%0);"                                 \
        ".set reorder"                                   \
        :                                                     \
        : "r"( r0 ), "r"( r1 )                                \
        : "$12", "$13", "memory" )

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

void Boxing_DrawModel_80104818(Mdl *m, void *mat, s32 ot, s32 depthBias) {
    s32 buf[0x200];
    SVECTOR *v;
    s32 *out;
    s16 *z;
    s16 n;
    s32 bias;

    SetGeomScreen(0x800);
    SetGeomOffset(0xA0, 0x80);
    SetRotMatrix(mat);
    SetTransMatrix(mat);
    out = buf - 1;
    z = (s16 *)0x1F7FFFFE;
    bias = (s16)depthBias; bias -= 0x800;
    v = (SVECTOR *)((u8 *)m + m->vertOfs);
    n = m->vertCount;
    gte_ldv0(v);
    gte_rtps();
    v++;

    while (n != 0) {
        out++;
        z++;
        n--;
        gte_ldv0(v);
        gte_stsxy(out);
        gte_rtps_zst(z, bias);
        v++;
    }

    Boxing_DrawModelPrims_80100CC0(m, buf, (s16 *)0x1F800000, ot + 0xFFC);
}
