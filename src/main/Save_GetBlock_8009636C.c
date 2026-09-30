/* Save_GetBlock_8009636C - verified byte-identical */
#include "ctx.h"
#include "card.h"

extern CardSlot D_800E00D8_save;

CardSlot *Save_GetBlock_8009636C(void) {
    return &D_800E00D8_save;
}
