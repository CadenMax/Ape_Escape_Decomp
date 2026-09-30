#include "ctx.h"
#include "zako.h"

typedef struct Pos3 {
    s16 x;
    s16 y;
    s16 z;
} Pos3;

extern void Effect_DrawGlow_8006AC50(Pos3 *, s32, s32);

void ZakoAI_Type10_AttachFx_801401DC(Zako *arg0) {
    Pos3 sp10;
    Pos3 *temp;

    temp = (Pos3 *)arg0->attach0;
    sp10.x = temp->x;
    sp10.y = temp->y + 0xDC;
    sp10.z = temp->z;
    Effect_DrawGlow_8006AC50(&sp10, 2, 1);
}
