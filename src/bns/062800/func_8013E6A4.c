#include "ctx.h"
#include "zako.h"

typedef struct SubStruct {
    u16 unk0;
    u16 unk2;
} SubStruct;

extern s32 func_8013E500(Zako *, s32, s32, s32, s32);
extern void func_8013E654(Zako *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 func_8013D54C(s32, s32, s32, s32, s32);
extern void func_8013E1F4(Zako *, s32);

void func_8013E6A4(Zako *e) {
    s32 var_s1;

    if (e->anim == 0xB) {
        var_s1 = func_8013E500(e, 0x14, 0x1F, 0x23, 0x14);
        if (e->animFrame == ((SubStruct *)e->animTable)[e->anim].unk0 + 0x23) {
            if (!(e->flags.w & 1)) {
                Obj_PlaySE_80055424(e, 0x67);
            }
        }
        func_8013E654(e, -1, 0x1F);
    } else {
        var_s1 = 1;
        func_8013E500(e, 0, 0x24, 0x2B, 0x1A);
        func_8013E654(e, 0x23, -1);
    }
    e->unkDE = func_8013D54C(0, e->slot, e->unk78, e->unk74, e->unkDE);
    func_8013E1F4(e, var_s1);
}
