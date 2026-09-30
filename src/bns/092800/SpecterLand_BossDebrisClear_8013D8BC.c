#include "ctx.h"

typedef struct {
    u8 unk0[0xA];
    u8 unkA;
    u8 unkB;
} Unk8013D8BC;

extern Unk8013D8BC D_80142368_debris[];

void SpecterLand_BossDebrisClear_8013D8BC(void) {
    s32 i;

    for (i = 79; i >= 0; i--) {
        D_80142368_debris[i].unkA = 0;
    }
}
