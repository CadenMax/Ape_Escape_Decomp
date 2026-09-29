#include "ctx.h"

typedef struct {
    u16 a, b;
} Key;

typedef struct {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x16];
    s16 *unk74;
    s16 *unk78;
    u8 pad7C[3];
    u8 unk7F;
    u8 pad80[8];
    Key *unk88;
} Obj;

extern void func_80030200(SVECTOR *, SVECTOR *);
extern void Obj_PlaySE_80055424(Obj *, s32);
extern void func_80059324(s16 *, Obj *, s32, SVECTOR *);
void func_8013F4C8(Obj *obj) {
    SVECTOR v;
    s16 *a;
    s16 *b;
    s32 t;

    t = obj->unk5C - obj->unk88[obj->unk7F].a;
    if (t >= 5 && t < 31) {
        t = (t - 5) % 5;
        if (t == 0) {
            a = obj->unk74;
            b = obj->unk78;
            v.vx = a[0] - b[0];
            v.vy = 0;
            v.vz = a[2] - b[2];
            func_80030200(&v, &v);
            v.vx /= 48;
            v.vy /= 48;
            v.vz /= 48;
            Obj_PlaySE_80055424(obj, 0x58);
            func_80059324(a, obj, 1, &v);
        } else if (t == 2) {
            Obj_PlaySE_80055424(obj, 0x58);
        }
    }
}
