#include "ctx.h"

typedef struct Entity {
    u8 pad0[0x50];
    u32 unk50;
    u8 pad54[0x5C - 0x54];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 pad81[0x88 - 0x81];
    u16 *unk88;
} Entity;

extern void func_8005698C(Entity *);
extern void func_80140E88(Entity *);

s32 func_80141110(Entity *arg0) {
    u32 state;

    func_8005698C(arg0);
    state = arg0->unk50 >> 0x1C;
    if (state == 6) {
        arg0->unk80 = state;
        arg0->unk7F = 0;
        arg0->unk5C = *arg0->unk88;
        func_80140E88(arg0);
        return 1;
    }
    return 0;
}
