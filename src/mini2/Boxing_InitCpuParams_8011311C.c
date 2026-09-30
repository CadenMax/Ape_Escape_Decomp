/* D_80135E2A is read through its constant address: the target load is an unsplit
 * macro (lui/lhu in $v0, so the beqz slot is filled from the branch target), which
 * a split-address symbol cannot produce; bytes are identical (tryx shows 2 masked
 * reloc-asymmetry diffs, relchk 0 mismatches). */
#include "ctx.h"

typedef struct {
    u8 pad0[0xC];
    u16 unkC;
    u8 padE[0x12];
} Entry;

extern u16 D_800BCE04_gameFlags;
extern Entry func_8012EB84[];

typedef struct {
    u8 pad0[0x778];
    Entry *unk778;
    s16 unk77C;
    s16 unk77E;
    u8 pad780[4];
    u16 unk784;
} Obj;

void Boxing_InitCpuParams_8011311C(Obj *o, s32 arg1) {
    s16 i;
    if (D_800BCE04_gameFlags & 0x200) {
        i = *(s16 *)0x80135E2A;
    } else {
        i = (arg1 & 1) + 1;
    }
    o->unk778 = &func_8012EB84[i];
    o->unk77E = 0;
    o->unk77C = 0;
    o->unk784 = o->unk778->unkC;
}
