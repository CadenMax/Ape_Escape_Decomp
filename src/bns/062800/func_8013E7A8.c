#include "ctx.h"

typedef struct {
    u8 pad0[0x5C];
    u16 frame;
    u8 pad5E[0x21];
    u8 animation, mode;
    u8 pad81[7];
    u16 *frames;
    u8 pad8C[0x54];
    u32 flags;
} Actor;

void func_8013E7A8(Actor *obj) {
    if (obj->animation == 11) {
        obj->mode = 12;
        switch (obj->flags & 1) {
        case 1:
            obj->animation = 12;
            obj->frame = obj->frames[24];
            break;
        default:
            obj->animation = 13;
            obj->frame = obj->frames[26];
        }
    } else {
        obj->mode = 3;
        obj->animation = 0;
        obj->frame = obj->frames[0];
    }
}
