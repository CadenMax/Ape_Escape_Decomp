#include "ctx.h"

typedef struct Actor {
    char unk00[0x50];
    u32 unk50;
} Actor;

extern void func_8013D7B8(void);
extern void func_80052600(Actor *);
extern void func_80052884(Actor *);

void func_8013D810(Actor *arg0) {
    if ((arg0->unk50 >> 0x1C) == 0xB) {
        func_8013D7B8();
        func_80052600(arg0);
        func_80052884(arg0);
    }
}
