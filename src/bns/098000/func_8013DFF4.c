#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x72];
    u8 unk72;
    u8 unk73[0xA];
    u8 unk7D;
} Entity;

extern void func_8013D8F0(Entity *, s32);
extern void func_8013DA44(Entity *);

void func_8013DFF4(Entity *arg0) {
    arg0->unk72 = 2;
    arg0->unk7D = 0x46;
    func_8013D8F0(arg0, 1);
    func_8013DA44(arg0);
}
