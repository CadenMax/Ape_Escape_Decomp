// tv_tower_room44_mechanism.c: TV Tower room 0x44's mechanisms (the boss event), 0x8013D000-0x8013D1A0,
// Mechanism_BossEventInit_8013D000 .. Unused_Mechanism1StateAtLeast4_8013D174 in address order (3 functions). One
// of the developers' original files, recovered from the link layout: it opens the overlay, at its load address; its
// object's data (0x8013D1A0-0x8013D1F0) follows, and this linker puts each object's data right behind its code, so
// the data closes the object (build/tu-map/bns.tsv). None of its other function starts is 16-aligned, and every
// object starts 16-aligned here, so nothing inside can begin another object. The file name is ours: no string in
// the overlay names a source file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 with gas.
#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "sound.h"
#include "tvtowerboss.h"
#include "player.h"
#include "zako.h"

s32 Mechanism_BossEventInit_8013D000(Mechanism *ev) {
    ev->unk6 = 0;
    ev->state = ev->unk8;
    return 0;
}

// Room 0x44 event: once Spike reaches z -0x7FF, state 0 plays cutscene 0 and starts the boss when it ends, state 2 starts the boss at once; when zako 0's status becomes 1 (the boss dies) it plays cutscene 1, then calls Game_Transition(0x12).
// Mechanism fields as Mechanism_BossEventUpdate_8013D014 uses them:
//   state: 0 and 2 wait for Spike z >= -0x7FF (0 calls Cutscene_Request_8009B890(0) -> 1, 2 starts the boss -> 3); 1 waits for Cutscene_IsActive 0, starts the boss -> 3; 3 until zako 0 status 1 -> Cutscene_Request_8009B890(1), 4; 4 waits for the cutscene, Game_Transition 0x12 -> 5
s32 Mechanism_BossEventUpdate_8013D014(Mechanism *ev) {
    if (D_800EC410_game.gameMode == GAME_MODE_TIME_ATTACK) {
        return 0;
    }

    switch (ev->state) {
    case BOSSEVENT_WAIT:
        if (D_800EC2CC_playerPosZ >= -0x7FF) {
            Cutscene_Request_8009B890(0);
            ev->state = BOSSEVENT_INTRO;
            Sound_StopAndUnload_800870A8(SOUND_UNLOAD_NONE);
        }
        break;
    case BOSSEVENT_INTRO:
        if (Cutscene_IsActive_8009B880() == CUTSCENEREQ_NONE) {
            ev->state = BOSSEVENT_FIGHT;
            TVTower_Boss_Start_80140760();
            Sound_StartBGM_80087534();
        }
        break;
    case BOSSEVENT_WAIT_NO_INTRO:
        if (D_800EC2CC_playerPosZ >= -0x7FF) {
            ev->state = BOSSEVENT_FIGHT;
            TVTower_Boss_Start_80140760();
        }
        break;
    case BOSSEVENT_FIGHT:
        if (D_800E6A7E_zako0Status == 1) {
            Cutscene_Request_8009B890(1);
            ev->state = BOSSEVENT_OUTRO;
            Sound_StopAndUnload_800870A8(SOUND_UNLOAD_NONE);
        }
        break;
    case BOSSEVENT_OUTRO:
        if (Cutscene_IsActive_8009B880() == CUTSCENEREQ_NONE) {
            ev->state = BOSSEVENT_DONE;
            Sound_StartBGM_80087534();
            Game_Transition_8005D130(TRANSITION_STAGE_CLEAR, D_800EC410_game.room, D_800EC410_game.entrance);
        }
        break;
    case BOSSEVENT_DONE:
        break;
    }

    return 0;
}

// No caller found in the overlay or main: returns mechanisms[1].state >= 4.
s32 Unused_Mechanism1StateAtLeast4_8013D174(void) {
    return D_800EC410_game.mechanisms[1].state >= 4;
}

// ---- Mechanism handler tables ----------------------------------------------

// The room mechanism tables in this file's data: D_800AF948_mechanismTables[room] (mechanism_save.c) holds each
// one's address, Mechanisms_StartRoom_8005B558 / Mechanisms_UpdateRoom_8005B6AC run its handlers with each entry of
// the handler's group: the inits up to the first init = 0, the updates up to the first update = 0. A handler whose
// definition takes another view of the entry, or no parameter, or extra ones, is cast to the table's type; it is still
// called with one argument, the entry (0 for a handler with no group).

// Room 0x44 (D_800AF948_mechanismTables).
MechanismHandler D_8013D1C0[] = {
    { (s32 (*)(Mechanism *))Mechanism_DefaultInit_80090FA0, StepPlatform_Update_800944C0, 0 },
    { Mechanism_BossEventInit_8013D000, Mechanism_BossEventUpdate_8013D014, 0 },
    { SlideDoor_Init_8008F800, SlideDoor_Update_8008F9B4, 0 },
    { 0 },
};
