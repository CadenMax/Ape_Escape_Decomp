#include "ctx.h"

typedef struct {
    unsigned char pad0[0x1E];
    short field1E;
    unsigned char pad20[4];
    int x, y, z;
    unsigned char pad30[0x2C];
    unsigned short frame;
    unsigned char pad5E[0x21];
    unsigned char state;
    unsigned char pad80[8];
    unsigned short *animation;
} Actor;

extern int Player_WithinXZ_80057114(int, int, int);
extern void func_80058240(Actor *, int, int, int, int, int, int);

void func_8013DE8C(Actor *actor)
{
    if (actor->state == 4) {
        if (actor->frame == actor->animation[actor->state * 2 + 1]) {
            actor->state = 2;
            actor->frame = actor->animation[4];
        }
    } else if (Player_WithinXZ_80057114(actor->x, actor->z, 200)) {
        actor->state = 4;
        actor->frame = actor->animation[8];
    }
    func_80058240(actor, 100, (short)actor->x, actor->field1E,
                  (short)actor->z, 1, 0x202);
}
