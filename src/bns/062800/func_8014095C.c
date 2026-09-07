#include "ctx.h"

typedef struct Anim {
    u16 unk0;
    u16 unk2;
} Anim;

typedef struct Entity {
    char unk00[0x5C];
    u16 unk5C;
    char unk5E[0x7F - 0x5E];
    u8 unk7F;
    char unk80[8];
    Anim *unk88;
} Entity;

extern void func_801408C8(Entity *arg0, s32 arg1);

void func_8014095C(Entity *arg0, s32 arg1, s32 arg2) {
    s32 diff;

    diff = arg0->unk5C - arg0->unk88[arg0->unk7F].unk0;
    if (diff == arg1) {
        func_801408C8(arg0, 1);
    } else if (diff == arg2) {
        func_801408C8(arg0, -1);
    }
}
