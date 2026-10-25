#include "ctx.h"
#include "zako.h"

extern unsigned short D_800AE9D2_rand2;
extern Zako *Zako_SpawnType_80056BE4(s16 type, s32 pos, s16 parent);

void Zako_Generator4_80057C14(void)
{
    ZakoGen *state = &D_800E7860_zakoGen;
    if (state->timer != 0) {
        state->timer--;
    }

    if (state->timer == 0) {
        if (Zako_SpawnType_80056BE4(D_800E6A20_zako[state->slot].type, 0, state->slot) != 0) {
            state->live++;
            D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
            state->timer = ((((unsigned int)D_800AE9D2_rand2 >> 8) * 5) >> 5) + 40;
        }
    }
}
