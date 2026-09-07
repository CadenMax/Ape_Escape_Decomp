#include "ctx.h"

typedef struct Entity2 {
    char pad0[0x7F];
    u8 unk7F;
    char pad80[0xCE - 0x80];
    u8 unkCE;
} Entity2;

extern void func_80052600(Entity2 *);

void func_801401D4(Entity2 *arg0) {
    arg0->unkCE = arg0->unk7F;
    func_80052600(arg0);
}
