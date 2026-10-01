#include "ctx.h"
#include "zako.h"

typedef struct Blk8 {
    char b[8];
} Blk8;

typedef struct Thing {
    char pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x5C - 0x30];
    u16 unk5C;
    u16 unk5E;
    Blk8 unk60;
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
        p->unk24 = z->posX;
        p->unk28 = z->posY;
        p->unk2C = z->posZ;
        p->unk60 = *(Blk8 *)&z->dir;
        old = p->unk5C;
        nw = old + 1;
        p->unk5C = nw;
        if (z->state == 5) {
            if ((u16)(old - 2) >= 0x10) {
                p->unk5C = 4;
            }
        } else if ((u16)nw >= 4) {
            p->unk5C = 0;
        }
        ZakoAI_Type42_DrawPart_8013F550(2);
    }
}
