#include "ctx.h"

typedef struct Entity {
    char unk00[0x5C];
    volatile u16 unk5C;
    char unk5E[0x7F - 0x5E];
    u8 unk7F;
    char unk80[0x88 - 0x80];
    u32 unk88;
    char unk8C[0xAE - 0x8C];
    s16 unkAE;
} Entity;

extern void func_80055480(void);
extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013EA38(Entity *arg0) {
    u16 *p;

    if (arg0->unkAE == 0) {
        func_80055480();
    }
    p = (u16 *)(arg0->unk7F * 4 + arg0->unk88);
    if ((arg0->unk5C == p[0]) || (arg0->unk5C == ((s32)(p[0] + p[1]) >> 1))) {
        Obj_PlaySE_80055424(arg0, 0x4B);
    }
}
