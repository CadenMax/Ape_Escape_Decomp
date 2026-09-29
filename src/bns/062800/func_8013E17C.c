#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x80];
    u8 unk80;
    u8 unk81[0x47];
    u8 unkC8;
} Entity;

extern void func_8013E15C(Entity *);
extern void Obj_Countdown_800558AC(Entity *, int);
extern void func_8013DD64(Entity *);
extern void func_8005218C(Entity *);
extern void func_80051E54(Entity *);

void func_8013E17C(Entity *arg0) {
    func_8013E15C(arg0);
    arg0->unk80 = 0xD;
    arg0->unkC8 = 0;
    Obj_Countdown_800558AC(arg0, 0x5A);
    func_8013DD64(arg0);
    func_8005218C(arg0);
    func_80051E54(arg0);
}
