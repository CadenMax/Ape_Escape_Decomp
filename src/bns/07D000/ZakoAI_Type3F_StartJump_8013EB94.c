#include "ctx.h"
#include "zako.h"

typedef struct Sub8013F660 {
    u8 pad0[0xC];
    u16 unkC;
    u8 padE[0x10 - 0xE];
    u16 unk10;
    u16 unk12;
} Sub8013F660;

void ZakoAI_Type3F_StartJump_8013EB94(Zako *arg0, s32 arg1) {
    Sub8013F660 *temp_v1;

    temp_v1 = (Sub8013F660 *)arg0->animTable;
    arg0->velZ = 0;
    arg0->velY = 0;
    arg0->velX = 0;
    arg0->anim = 3;
    arg0->animFrame = temp_v1->unkC;
    arg0->velY = -(arg1 * (s16) ((temp_v1->unk12 + 5) - temp_v1->unk10 - 1)) / 2;
}
