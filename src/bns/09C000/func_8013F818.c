#include "ctx.h"

typedef struct Entity {
    u8 pad0[0x50];
    u32 unk50;
    u8 pad54[0x81 - 0x54];
    s8 unk81;
} Entity;

typedef struct Obj721D0 {
    u8 pad0[0x24];
    s16 unk24;
} Obj721D0;

extern Obj721D0 *func_800721D0(int);
extern void Obj_PlaySE_80055424(Entity *, int);
extern void func_8013F418(Entity *);
extern void func_80051F3C(Entity *);

void func_8013F818(Entity *arg0) {
    if ((arg0->unk50 >> 28) == 0xB) {
        if ((func_800721D0((u16)arg0->unk50 & 0xFFF)->unk24 & 0xFF00) != 0xD00) {
            Obj_PlaySE_80055424(arg0, 0x15);
            func_8013F418(arg0);
            func_80051F3C(arg0);
            Obj_PlaySE_80055424(arg0, 0x69);
            arg0->unk81 = 0;
        }
    }
}
