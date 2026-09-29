#include "ctx.h"

typedef struct {
    u8 pad[0x34];
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    u8 pad2[0x78];
} Struct_800B4E00;

extern Struct_800B4E00 *D_800B4E00_cameras;
extern u8 D_800E69A8;

void func_8004B85C(void) {
    Struct_800B4E00 *p = D_800B4E00_cameras + D_800E69A8;
    p->unk34 = 0;
    p->unk36 = 0;
    p->unk35 = 0;
    p->unk37 = 0;
}
