#include "ctx.h"

typedef struct {
    s16 a;
    s16 b;
} Pair;

typedef struct {
    u8 pad0[0x1F8];
    Pair unk1F8[6];
    u8 pad210[0x248 - 0x210];
    u8 unk248;
} Obj;

extern void func_80107810(void *, s32, s32);
extern void func_801046C4(Obj *, s32);
extern void func_8010415C(Obj *, s32, void *);
extern void func_80103E5C(Obj *);
extern void func_80103F58(Obj *, s32, void *);

void func_801042A8(Obj *obj) {
    u8 buf[4];
    s32 i;
    func_80107810(buf, 0, 4);
    for (i = 0; i < 6; i++) {
        obj->unk1F8[i].a = 0;
        obj->unk1F8[i].b = 0;
    }
    func_801046C4(obj, 0);
    func_801046C4(obj, 1);
    switch (obj->unk248) {
    case 1:
        func_8010415C(obj, 0, buf);
        func_80103E5C(obj);
        break;
    case 2:
        func_8010415C(obj, 1, buf);
    case 0:
        func_80103E5C(obj);
        break;
    case 3:
        func_80103F58(obj, 0, buf);
        break;
    }
}
