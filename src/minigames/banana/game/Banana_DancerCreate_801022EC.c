#include "ctx.h"

typedef struct Struct801022EC {
    char unk0[0x24C];
    void *vtable;                       // C++ vtable pointer (D_801000B8_dancerVtable)
} Struct801022EC;

extern u8 D_801000B8_dancerVtable[];

Struct801022EC *Banana_DancerCreate_801022EC(Struct801022EC *self) {
    self->vtable = D_801000B8_dancerVtable;
    return self;
}
