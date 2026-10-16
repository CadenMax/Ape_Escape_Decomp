#include "ctx.h"

typedef struct {
    u16 x;                              // ZakoType28Shot.x
    u16 y;                              // ZakoType28Shot.y
    u16 z;                              // ZakoType28Shot.z
} Unk8013EFE4;

extern void Effect_Spawn_80069918(s32, u16 *);

void ZakoAI_Type28_ShotBurst_8013EFE4(Unk8013EFE4 *pos) {
    u16 fxPos[3];
    s32 i;

    i = 0;
    do {
        i += 1;
        fxPos[0] = pos->x;
        fxPos[1] = pos->y;
        fxPos[2] = pos->z;
        Effect_Spawn_80069918(0xA, fxPos);
    } while (i < 0x20);
}
