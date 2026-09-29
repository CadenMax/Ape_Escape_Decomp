#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Entity;

extern s32 func_8013E308(void);
extern void func_800555F8(Entity *, s32);
extern s32 func_8005656C(Entity *, s32, s32, s32, s32);
extern void func_8013E4C4(Entity *, s32);
extern void Obj_ApplyVelocity_80055510(Entity *);
extern void func_8013E654(Entity *, s32, s32);

void func_8013E814(Entity *arg0) {
    func_800555F8(arg0, func_8013E308());
    if (func_8005656C(arg0, arg0->unk24, arg0->unk28, arg0->unk2C, 0x2BC) == 0) {
        func_8013E4C4(arg0, 0xB);
    }
    Obj_ApplyVelocity_80055510(arg0);
    func_8013E654(arg0, 0, 0x12);
}
