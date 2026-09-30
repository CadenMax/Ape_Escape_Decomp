#include "ctx.h"
#include "zako.h"

typedef struct UnkBuf8 {
    char b[8];
} UnkBuf8;

typedef struct Entity {
    char pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x5C - 0x30];
    u16 unk5C;
    u16 unk5E;
    UnkBuf8 unk60;
    char pad68[0x80 - 0x68];
    u8 unk80;
    char pad81[0xC8 - 0x81];
    u8 unkC8;
    char padC9[0xE0 - 0xC9];
    s32 unkE0;
} Entity;

extern Entity D_80141868_type42AnimPart;
extern void ZakoAI_Type42_DrawPart_8013D41C(s32);

void ZakoAI_Type42_DrawAnimPart_8013E77C(Zako *arg0) {
    Entity *p = &D_80141868_type42AnimPart;
    u16 temp;
    s32 next;

    if (arg0->size != 0 && (arg0->flags.w & 1) && (u16)arg0->status != 1) {
        p->unk24 = arg0->posX;
        p->unk28 = arg0->posY;
        p->unk2C = arg0->posZ;
        p->unk60 = *(UnkBuf8 *)&arg0->dir;
        temp = p->unk5C;
        next = temp + 1;
        p->unk5C = next;
        if (arg0->state == 5) {
            if ((u16)(temp - 2) >= 0x10) {
                p->unk5C = 4;
            }
        } else if ((u16)next >= 4) {
            p->unk5C = 0;
        }
        ZakoAI_Type42_DrawPart_8013D41C(2);
    }
}
