#include "ctx.h"

typedef struct {
    unsigned char mode, count, actor, field3, field4, field5;
    unsigned short timer;
} State;

typedef struct {
    unsigned char pad0[0x7E];
    unsigned char type;
    unsigned char pad7F[0x65];
} Actor;

extern State D_800E7860;
extern Actor D_800E6A20_zako[];
extern unsigned short D_800AE9D2;
extern int func_80056BE4(int type, int *position, short actor);

void func_80057C14(void)
{
    State *state = &D_800E7860;
    if (state->timer != 0) {
        state->timer--;
    }
    if (state->timer == 0) {
        if (func_80056BE4(D_800E6A20_zako[state->actor].type, 0, state->actor) != 0) {
            state->count++;
            D_800AE9D2 = D_800AE9D2 * 5 + 1;
            state->timer = ((((unsigned int)D_800AE9D2 >> 8) * 5) >> 5) + 40;
        }
    }
}
