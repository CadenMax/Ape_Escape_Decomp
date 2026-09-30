#include "ctx.h"

/* VXY0-VXY2 written from general registers (with the hazard nops between the
 * writes), and VZ0-VZ2 loaded from an SVECTOR[3] -- local, gte_extra.h style */
#define gte_ldVXY012( r0, r1, r2 ) __asm__ volatile ( \
        "mtc2   %0, $0;"                              \
        "nop;"                                        \
        "mtc2   %1, $2;"                              \
        "nop;"                                        \
        "mtc2   %2, $4"                               \
        :                                             \
        : "r"( r0 ), "r"( r1 ), "r"( r2 ) )

#define gte_ldVZ012r( r0 ) __asm__ volatile ( \
        "lwc2   $1, 4( %0 );"                 \
        "lwc2   $3, 12( %0 );"                \
        "lwc2   $5, 20( %0 )"                 \
        :                                     \
        : "r"( r0 ) )

/* SXY0/SZ1, SXY1/SZ2, SXY2/SZ3 stored interleaved */
#define gte_stsxysz3c( r0 ) __asm__ volatile ( \
        "swc2   $12, 0( %0 );"                 \
        "swc2   $17, 4( %0 );"                 \
        "swc2   $13, 8( %0 );"                 \
        "swc2   $18, 12( %0 );"                \
        "swc2   $14, 16( %0 );"                \
        "swc2   $19, 20( %0 )"                 \
        :                                      \
        : "r"( r0 )                            \
        : "memory" )

typedef struct {
    u8 pad0[0x12];
    u16 count;
} ModelHdr;

typedef struct {
    s32 xy;
    s32 z;
} Vert;

typedef struct {
    ModelHdr *hdr;
    s32 pad4;
    s32 pad8;
    Vert *verts;
} Model;

void RoomModel_Project_8001610C(Model *model, MATRIX *m, s32 *out) {
    s32 i;
    s32 n;
    Vert *v;
    s32 xy0, xy1, xy2;

    i = 0;
    n = model->hdr->count;
    v = model->verts;
    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
    xy0 = v[0].xy;
    xy1 = v[1].xy;
    xy2 = v[2].xy;
    for (; i < n; i += 3) {
        gte_ldVXY012(xy0, xy1, xy2);
        gte_ldVZ012r(&v[i]);
        gte_rtpt();
        xy0 = v[i + 3].xy;
        xy1 = v[i + 4].xy;
        xy2 = v[i + 5].xy;
        gte_stsxysz3c(out);
        out += 6;
    }
}
