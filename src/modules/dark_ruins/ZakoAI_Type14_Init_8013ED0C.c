#include "ctx.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x44];
    s16 radius;                         // 0x44 Zako.radius
    s16 height;                         // 0x46 Zako.height (body height)
    s16 attack;                         // 0x48 Zako.attack
    s16 collFlags;                      // 0x4A Zako.collFlags
    char pad4C[0x5C - 0x4C];
    u16 animFrame;                      // 0x5C Zako.animFrame
    char pad5E[0x7F - 0x5E];
    u8 anim;                            // 0x7F Zako.anim
    u8 state;                           // 0x80 Zako.state
    char pad81[0x88 - 0x81];
    Entry *animTable;                   // 0x88 Zako.animTable
    char pad8C[0xA0 - 0x8C];
    s16 shadowSize;                     // 0xA0 Zako.shadowSize
    char padA2[0xA8 - 0xA2];
    s16 unkA8;
    char padAA[0xB0 - 0xAA];
    s16 turnSpeed;                      // 0xB0 Zako.turnSpeed
    char padB2[0xC8 - 0xB2];
    u8 size;                            // 0xC8 Zako.size
    char padC9[0xCD - 0xC9];
    u8 hitAnim;                         // 0xCD Zako.hitAnim
    char padCE[0xDC - 0xCE];
    u8 drops;                           // 0xDC Zako.drops
    char padDD[0xE0 - 0xDD];
    u32 flags;                          // 0xE0 Zako.flags
} Obj;

void ZakoAI_Type14_Init_8013ED0C(Obj *obj) {
    obj->shadowSize = 0x32;
    obj->turnSpeed = 0x88;
    obj->radius = 0x3C;
    obj->size = 6;
    obj->attack = 0x201;
    obj->collFlags = -0x7DFD;
    obj->hitAnim = 1;
    obj->drops = 2;
    obj->state = 1;
    obj->height = 0;
    obj->unkA8 = 0;
    obj->anim = 0;
    obj->flags |= 0x200000;
    obj->animFrame = obj->animTable[0].start;
}
