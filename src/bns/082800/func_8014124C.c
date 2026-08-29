#include "ctx.h"

typedef struct Actor {
    u8 unk00[0x50];
    u32 unk50;
} Actor;

extern void func_80052600(void);
extern void func_80052884(Actor *);

void func_8014124C(Actor *actor) {
    if ((actor->unk50 >> 0x1C) == 0xB) {
        func_80052600();
        func_80052884(actor);
    }
}
