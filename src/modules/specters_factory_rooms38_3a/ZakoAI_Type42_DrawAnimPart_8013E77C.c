#include "ctx.h"
#include "zako.h"

typedef struct UnkBuf8 {
    char b[8];
} UnkBuf8;

typedef struct Entity {
    char pad00[0x24];
    s32 posX;                           // 0x24 position
    s32 posY;                           // 0x28
    s32 posZ;                           // 0x2C
    char pad30[0x5C - 0x30];
    u16 animFrame;                      // 0x5C animation frame
    u16 unk5E;
    UnkBuf8 dir;                        // 0x60 facing, copied from the zako's dir
    char pad68[0x80 - 0x68];
    u8 unk80;
    char pad81[0xC8 - 0x81];
    u8 unkC8;
    char padC9[0xE0 - 0xC9];
    s32 unkE0;
} Entity;

extern Entity D_80141868_type42AnimPart;
extern void ZakoAI_Type42_DrawPart_8013D41C(s32);

void ZakoAI_Type42_DrawAnimPart_8013E77C(Zako *z) {
    Entity *p = &D_80141868_type42AnimPart;
    u16 frame;
    s32 next;

    if (z->size != 0 && (z->flags.w & 1) && (u16)z->status != 1) {
        p->posX = z->posX;
        p->posY = z->posY;
        p->posZ = z->posZ;
        p->dir = *(UnkBuf8 *)&z->dir;
        frame = p->animFrame;
        next = frame + 1;
        p->animFrame = next;

        if (z->state == 5) {
            if ((u16)(frame - 2) >= 0x10) {
                p->animFrame = 4;
            }
        } else if ((u16)next >= 4) {
            p->animFrame = 0;
        }

        ZakoAI_Type42_DrawPart_8013D41C(2);
    }
}
