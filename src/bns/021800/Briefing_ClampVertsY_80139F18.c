#include "ctx.h"

typedef struct Vtx3 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Vtx3;

extern Vtx3 D_800E7DC0_projVerts[];
extern Vtx3 D_800EA120[];

void Briefing_ClampVertsY_80139F18(s32 arg0, s32 arg1, s32 arg2) {
    Vtx3 *src;
    Vtx3 *dst;
    s32 i;

    src = D_800E7DC0_projVerts;
    dst = D_800EA120;
    switch (arg0) {
    case 0:
        for (i = 0; i < arg1; i++) {
            dst[i].unk0 = src[i].unk0;
            dst[i].unk2 = ((s16) src[i].unk2 < arg2) ? arg2 : src[i].unk2;
            dst[i].unk4 = src[i].unk4;
        }
        break;
    case 1:
        for (i = 0; i < arg1; i++) {
            dst[i].unk0 = src[i].unk0;
            dst[i].unk2 = (arg2 < (s16) src[i].unk2) ? arg2 : src[i].unk2;
            dst[i].unk4 = src[i].unk4;
        }
        break;
    }
}
