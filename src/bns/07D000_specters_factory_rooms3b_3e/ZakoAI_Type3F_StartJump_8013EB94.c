#include "ctx.h"
#include "zako.h"

typedef struct Sub8013F660 {
    u8 pad0[0xC];
    u16 unkC;
    u8 padE[0x10 - 0xE];
    u16 unk10;
    u16 unk12;
} Sub8013F660;

void ZakoAI_Type3F_StartJump_8013EB94(Zako *z, s32 arg1) {
    Sub8013F660 *anims;

    anims = (Sub8013F660 *)z->animTable;
    z->velZ = 0;
    z->velY = 0;
    z->velX = 0;
    z->anim = 3;
    z->animFrame = anims->unkC;
    z->velY = -(arg1 * (s16) ((anims->unk12 + 5) - anims->unk10 - 1)) / 2;
}
