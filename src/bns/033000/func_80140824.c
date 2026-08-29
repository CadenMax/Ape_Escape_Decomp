#include "ctx.h"

typedef struct Entity {
    char pad0[0x50];
    u32 unk50;
    char pad54[0x8];
    s16 unk5C;
    char pad5E[0x21];
    s8 unk7F;
    s8 unk80;
    char pad81[0x7];
    u16 *unk88;
} Entity;

extern void func_8005698C(Entity *);
extern void func_8014059C(Entity *);

s32 func_80140824(Entity *arg0) {
    u32 mode;

    func_8005698C(arg0);
    mode = arg0->unk50 >> 0x1C;
    if (mode == 6) {
        arg0->unk80 = (s8) mode;
        arg0->unk7F = 0;
        arg0->unk5C = *arg0->unk88;
        func_8014059C(arg0);
    } else {
        return 0;
    }
    return 1;
}
