#include "ctx.h"

typedef struct Entity {
    char pad0[0x5C];
    /* 0x5C */ s16 unk5C;
    char pad5E[0x7F - 0x5E];
    /* 0x7F */ s8 unk7F;
    /* 0x80 */ s8 unk80;
    char pad81[0x88 - 0x81];
    /* 0x88 */ u16 *unk88;
} Entity;

extern s32 func_8013D520(Entity *);

void func_8013D578(Entity *arg0) {
    if (func_8013D520(arg0) != 0) {
        arg0->unk80 = 0xB;
        arg0->unk7F = 0;
        arg0->unk5C = *arg0->unk88;
    }
}
