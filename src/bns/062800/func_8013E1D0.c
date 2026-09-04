#include "ctx.h"

typedef struct ObjX {
    /* 0x00 */ s8 pad0[0x7F];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ s8 pad80[0xCE - 0x80];
    /* 0xCE */ u8 unkCE;
} ObjX;

extern void func_80052600(ObjX *);

void func_8013E1D0(ObjX *obj) {
    obj->unkCE = obj->unk7F;
    func_80052600(obj);
}
