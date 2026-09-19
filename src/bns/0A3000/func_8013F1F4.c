#include "ctx.h"

typedef struct {
    u8 pad[8];
    s16 mode, id;
} Entry;

typedef struct {
    u8 pad0[0x5C];
    u16 frame;
    u8 pad5E[0x16];
    Entry *left, *right;
    u8 pad7C[3];
    u8 animation;
    u8 pad80[8];
    u16 *frames;
} Actor;

void func_8013F1F4(Actor *obj, s32 animation) {
    Entry *left, *right;

    obj->animation = animation;
    obj->frame = obj->frames[obj->animation * 2];
    left = obj->left;
    right = obj->right;
    switch (animation) {
    case 9:
        right->mode = 7;
        left->mode = 7;
        left->id = 0x5D;
        right->id = 0x5E;
        return;
    case 8:
        right->mode = 0x11;
        left->mode = 0x11;
        left->id = 0xE5;
        right->id = -1;
        return;
    case 5:
        right->mode = 0x10;
        left->mode = 0x10;
        left->id = 0xCB;
        right->id = 0xC5;
        return;
    }
}
