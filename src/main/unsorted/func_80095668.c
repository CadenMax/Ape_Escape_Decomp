#include "ctx.h"

extern void func_8007B3D4(s32 arg0);
extern void func_80064268(s32 arg0);

typedef struct {
    u8 pad[0xE0];
    u32 unkE0;
} StructEC2A0;

extern StructEC2A0 D_800EC2A0;

s32 func_80095668(void) {
    // register bindings: base in a0, value in v1 (plain locals swap them); needed for the byte match
    register StructEC2A0 *p asm("a0");
    register u32 val asm("v1");
    func_8007B3D4(0xB);
    func_80064268(0);
    p = &D_800EC2A0;
    val = p->unkE0;
    p->unkE0 = val | 0x20;
    return 0;
}
