#include "ctx.h"

typedef struct Struct801022EC {
    char unk0[0x24C];
    void *unk24C;
} Struct801022EC;

extern u8 D_801000B8_dancerVtable[];

Struct801022EC *Banana_DancerCreate_801022EC(Struct801022EC *arg0) {
    arg0->unk24C = D_801000B8_dancerVtable;
    return arg0;
}
