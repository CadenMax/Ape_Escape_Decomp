#include "ctx.h"
#include "tvtowerboss.h"

typedef struct Actor {
    char pad[0x74];
    s32 unk74;
} Actor;

extern u8 D_80143718_effectScripts[];
extern void Effect_SpawnFrom_8006974C(s32, Actor *, u8 *, s32);

void TVTower_SpawnStreaks8_8013DE24(Actor *pos, s32 arg1, s32 arg2) {
    s32 i;

    i = 8;
    do {
        Effect_SpawnFrom_8006974C(0xCE, pos, D_80143718_effectScripts, 0);
        i -= 1;
    } while (i > 0);
}
