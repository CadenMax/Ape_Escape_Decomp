#include "ctx.h"

typedef struct {
    u8 unk0[10];
    u8 unkA;
    u8 unkB;
} Unk80143F08;

extern Unk80143F08 D_80143F08_debris[];

void TVTower_ClearDebris_8013D52C(void) {
    s32 i;

    for (i = 79; i >= 0; i--) {
        D_80143F08_debris[i].unkA = 0;
    }
}
