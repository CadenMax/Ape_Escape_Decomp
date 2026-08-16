#include "ctx.h"

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
} Struct800A8290;

extern Struct800A8290 D_800A8290[];

s16 func_80010CC0(s32 arg0) {
    return D_800A8290[arg0].unk4;
}
