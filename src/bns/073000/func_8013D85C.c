#include "ctx.h"

typedef struct Entity {
    char pad0[0x96];
    s16 unk96;
    char pad98[0x12];
    s16 unkAA;
} Entity;

extern void func_80055A08(Entity *, s32);
extern s32 func_8002FB70(s32);
extern int abs(int);

void func_8013D85C(Entity *arg0, s32 arg1, s32 arg2) {
    func_80055A08(arg0, 0x3C);
    if (arg2 < abs(arg1)) {
        arg1 = (arg1 > 0) ? arg2 : -arg2;
    }
    arg0->unk96 = (s16) (arg1 + ((func_8002FB70(arg0->unkAA) * 0x1E) >> 0xC));
}
