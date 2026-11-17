// final_get_mechanism.c: Final Get's mechanism (the boss fight start), 0x80142B40-0x80142CC4,
// Mechanism_BossStartInit_80142B40 .. Mechanism_BossStartUpdate_80142B54 in address order (2 functions). One of the
// developers' original files, recovered from the link layout: it starts at 0x80142B40, right behind final_get.c's
// data block (0x80141C50-0x80142B40), so it begins a new object; 0x80142B54 is not 16-aligned, so it continues it;
// its object's data (the switch table at 0x80142CD0 and the handler table at 0x80142CF0) follows, and this linker
// puts each object's data right behind its code (build/tu-map/bns.tsv). The file name is ours: no string in the overlay names a source
// file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 with gas.
#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "sound.h"
#include "finalget.h"
#include "player.h"
#include "zako.h"

// ---- Mechanisms -----------------------------------------------------------

// Room 0x57's only mechanism handler pair: D_800AF948_mechanismTables[0x57] points at 0x80142CF0 = {this, Update}.
// Mechanism fields as Mechanism_BossStartInit_80142B40 uses them:
//   unk8: start state: Init copies it to state
s32 Mechanism_BossStartInit_80142B40(Mechanism *self) {
    self->unk6 = 0;
    self->state = self->unk8;
    return 0;
}

// State 0 (or 2) waits for transitionReq 3 with the player state flags' high nibble 1-3; state 0 then plays cutscene
// 0xD (state 1) and, once it is over, state 3 starts the boss fight (FinalGet_BossStartFight) and the BGM; state 2
// starts them straight away. State 3 waits for D_800E6A7E_zako0Status == 1, then state 5. Nothing runs in mode 0x13.
s32 Mechanism_BossStartUpdate_80142B54(Mechanism *self) {
    s32 f;

    if (D_800EC410_game.gameMode == GAME_MODE_TIME_ATTACK) {
        return 0;
    }

    switch (self->state) {
    case BOSSSTART_WAIT:
        if (D_800EC410_game.transitionReq.b != TRANSITION_PLAYING) {
            return 0;
        }

        f = D_800EC310_playerStateFlags & PLAYER_CLASS_MASK;
        if (f != 0x10 && f != PLAYER_CLASS_WALK && f != PLAYER_CLASS_RUN) {
            return 0;
        }

        self->state = BOSSSTART_INTRO;
        Cutscene_Request_8009B890(0xD);
        return 0;
    case BOSSSTART_INTRO:
        if (Cutscene_IsActive_8009B880() == CUTSCENEREQ_NONE) {
            self->state = BOSSSTART_FIGHT;
            FinalGet_BossStartFight_8013F370();
            Sound_StartBGM_80087534();
        }
        break;
    case BOSSSTART_WAIT_NO_INTRO:
        if (D_800EC410_game.transitionReq.b != TRANSITION_PLAYING) {
            return 0;
        }

        f = D_800EC310_playerStateFlags & PLAYER_CLASS_MASK;
        if (f != 0x10 && f != PLAYER_CLASS_WALK && f != PLAYER_CLASS_RUN) {
            return 0;
        }

        self->state = BOSSSTART_FIGHT;
        FinalGet_BossStartFight_8013F370();
        Sound_StartBGM_80087534();
        break;
    case BOSSSTART_FIGHT:
        if (D_800E6A7E_zako0Status != 1) {
            return 0;
        }

        self->state = BOSSSTART_DONE;
        break;
    case 4:
    case BOSSSTART_DONE:
        break;
    }

    return 0;
}
