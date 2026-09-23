#include "ctx.h"
typedef struct { u8 pad[0x36]; u8 unk36; u8 unk37; } P;
void func_80114040(P *p) {
    u8 t = p->unk36;
    p->unk36 = 0;
    p->unk37 = t;
}
