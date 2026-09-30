#include "ctx.h"
#include "zako.h"

typedef struct Unk88Entry {
    u16 unk0;
    u16 unk2;
} Unk88Entry;

extern void func_80052600(Zako *);
extern void func_80052884(Zako *);

s32 func_8013DFF0(Zako *arg0) {
    if ((arg0->contact >> 0x1C) == 0xB) {
        arg0->flags.w &= 0xFF3FFFFF;
        arg0->prevAnim = arg0->anim;
        arg0->anim = arg0->unkCD;
        arg0->animFrame = ((Unk88Entry *)arg0->animTable)[arg0->anim].unk0;
        func_80052600(arg0);
        func_80052884(arg0);
        return 1;
    }
    return 0;
}
