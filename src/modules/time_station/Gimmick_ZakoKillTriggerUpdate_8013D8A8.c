#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void Gimmick_Trigger_8008FD10(s16, SpawnEntry *);

// Triggers entry unk8 once game.zakoKills (0x8168) reaches unkA.
s32 Gimmick_ZakoKillTriggerUpdate_8013D8A8(SpawnEntry *spawn) {
    if (D_800EC410_game.zakoKills >= spawn->unkA) {
        Gimmick_Trigger_8008FD10(spawn->unk8, spawn);
    }
    return 0;
}
