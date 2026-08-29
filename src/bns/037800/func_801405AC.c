#include "ctx.h"

typedef struct Actor {
    u8 unk00[0x50];
    u32 unk50;
} Actor;

extern void func_80140538(void);
extern void func_80052600(Actor *);
extern void func_80052884(Actor *);

void func_801405AC(Actor *arg0) {
    if ((arg0->unk50 >> 0x1C) == 0xB) {
        func_80140538();
        func_80052600(arg0);
        func_80052884(arg0);
    }
}
