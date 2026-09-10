#include "ctx.h"

typedef struct {
    unsigned char pad0[0x5C];
    unsigned short frame;
    unsigned char pad5E[2];
    short field60;
    unsigned char pad62[2];
    short field64;
    unsigned char pad66[0x19];
    unsigned char state;
    unsigned char pad80[8];
    unsigned short *animation;
    unsigned char pad8C[0x20];
    short angle;
} Actor;

extern unsigned short D_800AE9D0;
extern int func_8002FC40(int);
extern int func_8002FB70(int);

void func_8013F010(Actor *actor)
{
    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    actor->angle = (((D_800AE9D0 >> 8) * 4096) / 255) % 4096;
    actor->field60 = func_8002FC40(actor->angle);
    actor->field64 = func_8002FB70(actor->angle);
    actor->frame = actor->animation[actor->state * 2] +
        (((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) *
         (actor->animation[actor->state * 2 + 1] - actor->animation[actor->state * 2])) / 255;
}
