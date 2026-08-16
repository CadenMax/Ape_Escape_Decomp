#include "ctx.h"

typedef struct {
    s8 pad[6];
    s16 unk6;
} Struct_D_800A8290;

extern Struct_D_800A8290 D_800A8290[];

s16 func_80010CA4(s32 arg0) {
    return D_800A8290[arg0].unk6;
}
