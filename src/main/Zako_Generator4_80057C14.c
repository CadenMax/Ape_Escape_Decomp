#include "ctx.h"
#include "zako.h"

typedef struct {
    unsigned char mode, count, actor, field3, field4, field5;
    unsigned short timer;
} State;

extern State D_800E7860_zakoGen;
extern Zako D_800E6A20_zako[];
extern unsigned short D_800AE9D2_rand2;
extern int Zako_SpawnType_80056BE4(int type, int *position, short actor);

void Zako_Generator4_80057C14(void)
{
    State *state = &D_800E7860_zakoGen;
    if (state->timer != 0) {
        state->timer--;
    }
    if (state->timer == 0) {
        if (Zako_SpawnType_80056BE4(D_800E6A20_zako[state->actor].type, 0, state->actor) != 0) {
            state->count++;
            D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
            state->timer = ((((unsigned int)D_800AE9D2_rand2 >> 8) * 5) >> 5) + 40;
        }
    }
}
