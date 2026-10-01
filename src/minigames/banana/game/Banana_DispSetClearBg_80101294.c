#include "ctx.h"

typedef struct {
    u8 pad0[0x85];
    u8 unk85;
    u8 pad86[0xA4 - 0x86];
    u8 unkA4;
    u8 padA5[0x100 - 0xA5];
    u8 unk100;
} Obj;

void Banana_DispSetClearBg_80101294(Obj *o, u8 f) {
    u8 v = (f != 0);

    o->unk85 = v;
    o->unkA4 = v;
    o->unk100 = o->unk85;
}
