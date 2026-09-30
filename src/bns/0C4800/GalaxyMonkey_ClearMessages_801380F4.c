#include "ctx.h"
#include "galaxymonkey.h"
extern GalaxyText D_8013FCC0;

void GalaxyMonkey_ClearMessages_801380F4(void)
{
    GalaxyText *state = &D_8013FCC0;
    int index;

    state->state = 0;
    for (index = 5; index >= 0; index--) {
        state->popups[index].timer = 0;
    }
}
