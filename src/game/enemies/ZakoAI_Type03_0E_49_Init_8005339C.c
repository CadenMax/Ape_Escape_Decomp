#include "ctx.h"

typedef struct Unk5339C {
    u8 pad0[0x44]; // 0x00
    s16 radius; // 0x44
    s16 height;                         // 0x46 Zako.height (body height)
    s16 attack; // 0x48
    s16 collFlags; // 0x4A
    u8 pad4C[0x5C - 0x4C]; // 0x4C
    s16 animFrame; // 0x5C
    u8 pad5E[0x7E - 0x5E]; // 0x5E
    u8 type; // 0x7E
    u8 anim; // 0x7F
    u8 unk80; // 0x80
    u8 life; // 0x81
    u8 pad82[0x88 - 0x82]; // 0x82
    u16 *animTable; // 0x88
    u8 pad8C[0xA0 - 0x8C]; // 0x8C
    s16 shadowSize; // 0xA0
    u8 padA2[0xA8 - 0xA2]; // 0xA2
    s16 unkA8; // 0xA8
    u8 padAA[0xB0 - 0xAA]; // 0xAA
    s16 turnSpeed; // 0xB0
    u8 padB2[0xC8 - 0xB2]; // 0xB2
    u8 size; // 0xC8
    u8 padC9[0xCD - 0xC9]; // 0xC9
    u8 hitAnim; // 0xCD
    u8 padCE[0xDC - 0xCE]; // 0xCE
    u8 drops; // 0xDC
    u8 padDD[0xE0 - 0xDD]; // 0xDD
    s32 flags; // 0xE0
} Unk5339C;

void ZakoAI_Type03_0E_49_Init_8005339C(Unk5339C *z) {
    s32 type;

    z->shadowSize = 0x32;
    z->unkA8 = 8;
    z->turnSpeed = 0x5B;
    z->attack = 1;
    z->collFlags = -0x3EFD;
    z->radius = 0x5A;
    z->height = 0xE4;
    type = z->type;
    z->hitAnim = 2;
    z->flags |= 0x10000;

    switch (type) {
    case 0xE:
        z->attack = 0;
        z->collFlags = -0x3EFF;
        break;
    case 0x49:
        z->size = 5;
        z->life = 5;
        z->drops = 2;
        break;
    case 0x3:
        z->drops = 0;
        break;
    }

    z->anim = 0;
    z->animFrame = *z->animTable;
}
