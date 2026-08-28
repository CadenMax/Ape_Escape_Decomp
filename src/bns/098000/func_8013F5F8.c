#include "ctx.h"

typedef struct SubEntity {
    u8 pad0[0x10];
    u16 unk10;
} SubEntity;

typedef struct Entity {
    u8 pad0[0x5C];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 pad81[0x88 - 0x81];
    SubEntity *unk88;
} Entity;

extern s32 D_80140D40;
extern void func_80052058(Entity *, s32);
extern void func_8013F490(Entity *);

void func_8013F5F8(Entity *arg0) {
    arg0->unk80 = 3;
    arg0->unk7F = 4;
    D_80140D40 = 0;
    arg0->unk5C = arg0->unk88->unk10;
    func_80052058(arg0, 0x56);
    func_8013F490(arg0);
}
