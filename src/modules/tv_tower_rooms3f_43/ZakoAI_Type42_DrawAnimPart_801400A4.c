#include "ctx.h"
#include "zako.h"

typedef struct Blk8 {
    char b[8];
} Blk8;

typedef struct Thing {
    char pad00[0x24];
    s32 posX;                           // position (the zako's)
    s32 posY;                           // position
    s32 posZ;                           // position
    char pad30[0x5C - 0x30];
    u16 animFrame;                      // animation frame, cycled 0-3 (4-0x12 in state 5)
    u16 unk5E;
    Blk8 dir;                           // facing (the zako's)
    char pad68[0x80 - 0x68];
    u8 unk80;
    char pad81[0xC8 - 0x81];
    u8 unkC8;
    char padC9[0xE0 - 0xC9];
    u32 unkE0;
} Thing;

extern Thing D_80144770_type42AnimPart;
extern void ZakoAI_Type42_DrawPart_8013F550(s32 arg0);

void ZakoAI_Type42_DrawAnimPart_801400A4(Zako *z) {
    Thing *p = &D_80144770_type42AnimPart;
    u16 old;
    s32 nw;

    if ((z->size != 0) && (z->flags.w & 1) && ((u16)z->status != 1)) {
        p->posX = z->posX;
        p->posY = z->posY;
        p->posZ = z->posZ;
        p->dir = *(Blk8 *)&z->dir;
        old = p->animFrame;
        nw = old + 1;
        p->animFrame = nw;

        if (z->state == 5) {
            if ((u16)(old - 2) >= 0x10) {
                p->animFrame = 4;
            }
        } else if ((u16)nw >= 4) {
            p->animFrame = 0;
        }

        ZakoAI_Type42_DrawPart_8013F550(2);
    }
}
