#include "ctx.h"

typedef struct {
    u8 pad[0x81];
    u8 unk81;
    u8 pad2[0x2E];
} UnkStruct_800B4E00;

extern u8 D_800E69A8;
extern UnkStruct_800B4E00 *D_800B4E00_cameras;

void func_8004AA44(void) {
    UnkStruct_800B4E00 *p = D_800B4E00_cameras + D_800E69A8;
    p->unk81 = 1;
}
