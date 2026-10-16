#include "ctx.h"
#include "zako.h"

typedef struct Sub8013F660 {
    u8 pad0[0xC];
    u16 anim3Start;                     // animTable[3].start: first frame of anim 3, set as the jump starts
    u8 padE[0x10 - 0xE];
    u16 anim4Start;                     // animTable[4].start
    u16 anim4End;                       // animTable[4].end
} Sub8013F660;

void ZakoAI_Type3F_StartJump_8013EB94(Zako *z, s32 arg1) {
    Sub8013F660 *anims;

    anims = (Sub8013F660 *)z->animTable;
    z->velZ = 0;
    z->velY = 0;
    z->velX = 0;
    z->anim = 3;
    z->animFrame = anims->anim3Start;
    z->velY = -(arg1 * (s16) ((anims->anim4End + 5) - anims->anim4Start - 1)) / 2;
}
