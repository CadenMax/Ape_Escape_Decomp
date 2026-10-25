#include "ctx.h"

typedef struct {
    s16 a;
    s16 b;
} Pair;

typedef struct {
    u8 pad0[0x1F8];
    Pair off[6];                        // per-part offset added to pos (x = a, y = b)
    u8 pad210[0x248 - 0x210];
    u8 move;                            // 0 none, 1 lift foot 0, 2 lift foot 1, 3 jump
} Obj;

extern void func_80107810(void *, s32, s32);
extern void Banana_DancerArmUpdate_801046C4(Obj *, s32);
extern s32 Banana_DancerLiftFoot_8010415C(Obj *o, s32 i, u8 *out);
extern void Banana_DancerBounce_80103E5C(Obj *);
extern u8 Banana_DancerJump_80103F58(Obj *o, u8 flag, u8 *pkt);

void Banana_DancerAnimate_801042A8(Obj *obj) {
    u8 buf[4];
    s32 i;
    func_80107810(buf, 0, 4);

    for (i = 0; i < 6; i++) {
        obj->off[i].a = 0;
        obj->off[i].b = 0;
    }

    Banana_DancerArmUpdate_801046C4(obj, 0);
    Banana_DancerArmUpdate_801046C4(obj, 1);

    switch (obj->move) {
    case 1:
        Banana_DancerLiftFoot_8010415C(obj, 0, buf);
        Banana_DancerBounce_80103E5C(obj);
        break;
    case 2:
        Banana_DancerLiftFoot_8010415C(obj, 1, buf);
    case 0:
        Banana_DancerBounce_80103E5C(obj);
        break;
    case 3:
        Banana_DancerJump_80103F58(obj, 0, buf);
        break;
    }
}
