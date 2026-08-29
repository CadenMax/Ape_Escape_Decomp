#include "ctx.h"

typedef struct Entity {
    u8 pad[0x50];
    u32 unk50;
} Entity;

extern void func_80052600(void);
extern void func_80052884(Entity *);
extern void func_8013E5FC(Entity *);

void func_8013E670(Entity *arg0) {
    if ((arg0->unk50 >> 0x1C) == 0xB) {
        func_80052600();
        func_80052884(arg0);
        func_8013E5FC(arg0);
    }
}
