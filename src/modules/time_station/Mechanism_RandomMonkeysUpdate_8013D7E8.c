#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "monkey.h"

extern Game D_800EC410_game;
extern Monkey D_800E55C0_monkeys[8];

extern void Mechanism_Trigger_8008FD10(s16, Mechanism *);

// Reads the six entries listed in unkC..unk16: each one that has left state 0 marks monkey unk8 - 1 (when set) as
// state 2 (empty/removed, include/monkey.h); when exactly three have, triggers entry unkA (every frame while the count is 3).
s32 Mechanism_RandomMonkeysUpdate_8013D7E8(Mechanism *spawn) {
    s32 n;
    s32 i;
    s16 *list;
    Mechanism *e;

    n = 0;
    list = &spawn->type;

    for (i = 2; i < 8; i++) {
        e = &D_800EC410_game.mechanisms[list[i + 4]];
        if (e->state != 0) {
            if (e->unk8 != 0) {
                D_800E55C0_monkeys[e->unk8 - 1].state = 2;
            }

            n++;
        }
    }

    if (n == 3) {
        Mechanism_Trigger_8008FD10(spawn->unkA, spawn);
    }

    return 0;
}
