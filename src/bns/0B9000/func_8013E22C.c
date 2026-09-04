#include "ctx.h"

typedef struct Ent {
    u8 unk00[0x18];
    u16 unk18;
    u8 unk1A[0x18];
    s16 unk32;
    u8 unk34[0x48];
    s8 unk7C;
} Ent;

extern s32 func_8008850C(s32 arg0, s32 arg1, void *arg2);

void func_8013E22C(Ent *ent) {
    if (ent->unk7C == -1) {
        ent->unk7C = func_8008850C(0x7065, 0x1000, (u8 *)ent + 0x24);
    }
}
