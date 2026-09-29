#include "ctx.h"

typedef struct Entity {
    u8 pad[0x50];
    u32 unk50;
} Entity;

extern int func_800721D0(int);
extern void func_8005242C(Entity *, int);
extern void Sound_PlaySE_800878D0(int);

void func_8013EB8C(Entity *arg0) {
    if ((arg0->unk50 >> 0x1C) == 0xB) {
        func_8005242C(arg0, func_800721D0(*(u16 *)&arg0->unk50 & 0xFFF));
        Sound_PlaySE_800878D0(0x5F);
        Sound_PlaySE_800878D0(0x15);
    }
}
