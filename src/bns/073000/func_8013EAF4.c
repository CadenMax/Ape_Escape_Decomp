#include "ctx.h"

typedef struct Entity {
    s8 unk00[0x80];
    s8 unk80;
    s8 unk81[0x19];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
} Entity;

extern s32 func_80056030(Entity *, s32, s32, s32);
extern void func_80055AC0(Entity *, s16, s16, s16);
extern void func_8013EA38(Entity *);
extern s32 func_8013EABC(Entity *);

void func_8013EAF4(Entity *arg0) {
    func_80055AC0(arg0, arg0->unk9A, arg0->unk9E, (s16)func_80056030(arg0, 0x3C, 0, 0));
    func_8013EA38(arg0);
    if (func_8013EABC(arg0) != 0) {
        arg0->unk80 = 0xA;
    }
}
