#include "ctx.h"

extern u8 D_80100030_bxheadName;
extern u8 D_8014B7A0_boxerModelBufs;
extern void Boxing_LoadFile_801112FC(void *, void *);

void Boxing_LoadHeads_80110464(void) {
    Boxing_LoadFile_801112FC(&D_80100030_bxheadName, &D_8014B7A0_boxerModelBufs);
}
