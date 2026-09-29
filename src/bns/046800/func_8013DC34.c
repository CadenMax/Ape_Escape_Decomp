#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    s32 unk24;
    char unk28[0x4];
    s32 unk2C;
    char unk30[0x5C];
    u16 unk8C;
    char unk8E[0x6];
    s16 unk94;
    char unk96[0x2];
    s16 unk98;
    char unk9A[0x22];
    s16 unkBC;
    char unkBE[0x2];
    s16 unkC0;
} Entity;

extern s32 func_8013DBAC(Entity *, s16);
extern void func_8013DB6C(Entity *);
extern void Obj_ApplyVelocity_80055510(Entity *);
extern s32 func_80055AC0(Entity *, s16, s16, s16);
extern void func_8013DAD8(Entity *);

s32 func_8013DC34(Entity *arg0, s16 arg1) {
    s32 var_s1;

    var_s1 = 0;
    if (arg0->unk8C != 0) {
        if (func_8013DBAC(arg0, arg1) != 0) {
            func_8013DB6C(arg0);
            var_s1 = 1;
        }
        Obj_ApplyVelocity_80055510(arg0);
    } else {
        if (func_80055AC0(arg0, arg0->unkBC, arg0->unkC0, arg1) != 0) {
            func_8013DB6C(arg0);
            var_s1 = 1;
        }
        func_8013DAD8(arg0);
        arg0->unk24 = arg0->unk24 + arg0->unk94;
        arg0->unk2C = arg0->unk2C + arg0->unk98;
    }
    return var_s1;
}
