#include "ctx.h"
#include "boxer.h"

extern u8 *D_800BCE80_anims;

void Boxing_StartAnimScript_8010A3CC(Boxer *o, u16 *p) {
    u16 flags;
    s16 v;

    flags = *p++;
    if (flags & 1) {
        o->x = *p++;
    }
    if (flags & 2) {
        o->y = *p++;
    }
    if (flags & 4) {
        o->z = *p++;
    }
    if (flags & 8) {
        o->facing = *p++;
    }
    o->animScript = p;
    o->animFrame = 0;
    o->altHeadIndex = 0;
    v = *o->animScript++;
    while (v < 0) {
        switch (v & 0xFF00) {
        default:
            o->animScript += v;
            break;
        case 0x8100:
            o->animScript -= 2;
            return;
        case 0x8000:
            o->altHeadIndex = v & 0xFF;
            break;
        }
        v = *o->animScript++;
    }
    o->anim = D_800BCE80_anims + ((s32 *)D_800BCE80_anims)[v];
}
