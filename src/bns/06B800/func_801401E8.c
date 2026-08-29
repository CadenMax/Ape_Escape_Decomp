#include "ctx.h"

typedef struct Unk801401E8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk801401E8;

typedef struct Obj801401E8 {
    char pad[0x74];
    Unk801401E8 *unk74;
} Obj801401E8;

extern void func_8006AC50(SVECTOR *, s32, s32);

void func_801401E8(Obj801401E8 *arg0) {
    SVECTOR sp10;
    Unk801401E8 *p;

    p = arg0->unk74;
    sp10.vx = p->unk0;
    sp10.vy = p->unk2 + 0xDC;
    sp10.vz = p->unk4;
    func_8006AC50(&sp10, 2, 0);
}
