#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 a, b;
} Key;

extern void func_8013D430(Zako *, s32, s32, s32);
extern void func_8013D4C8(Zako *);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
s32 func_8013D520(Zako *obj) {
    if (!((obj->flags.w >> 11) & 1)) {
        switch (obj->state) {
        case 5:
            if (obj->animFrame == ((Key *)obj->animTable)[obj->anim].a + 2) {
                func_8013D430(obj, 0x32, 1, 0x203);
            }
            break;
        case 1:
            func_8013D4C8(obj);
            if (Player_WithinXZ_80057114(obj->posX, obj->posZ, 0x400)) {
                func_8013D430(obj, 0, 0xB01, 0x200);
            }
            break;
        case 7:
        case 8:
        case 9:
        case 10:
            break;
        default:
            func_8013D430(obj, 0, 0xB01, 0x200);
            break;
        }
    }
}
