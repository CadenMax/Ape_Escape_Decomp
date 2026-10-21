#include "ctx.h"

typedef struct Vtx3 {
    u16 sx;                             // projected screen x
    u16 sy;                             // projected screen y
    u16 sz;                             // projected depth (low half of SZ)
    u16 unk6;
} Vtx3;

extern Vtx3 D_800E7DC0_projVerts[];
extern Vtx3 D_800EA120_vertWork[];

void Briefing_ClampVertsY_80139F18(s32 mode, s32 count, s32 limit) {
    Vtx3 *src;
    Vtx3 *dst;
    s32 i;

    src = D_800E7DC0_projVerts;
    dst = D_800EA120_vertWork;

    switch (mode) {
    case 0:
        for (i = 0; i < count; i++) {
            dst[i].sx = src[i].sx;
            dst[i].sy = ((s16) src[i].sy < limit) ? limit : src[i].sy;
            dst[i].sz = src[i].sz;
        }
        break;
    case 1:
        for (i = 0; i < count; i++) {
            dst[i].sx = src[i].sx;
            dst[i].sy = (limit < (s16) src[i].sy) ? limit : src[i].sy;
            dst[i].sz = src[i].sz;
        }
        break;
    }
}
