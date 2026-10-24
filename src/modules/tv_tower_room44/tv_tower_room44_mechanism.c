// tv_tower_room44_mechanism.c: TV Tower room 0x44's mechanisms (the boss event), 0x8013D000-0x8013D1A0,
// Mechanism_BossEventInit_8013D000 .. Unused_Mechanism1StateAtLeast4_8013D174 in address order (3 functions). One
// of the developers' original files, recovered from the link layout: it opens the module, at its load address; its
// object's data (0x8013D1A0-0x8013D1F0) follows, and this linker puts each object's data right behind its code, so
// the data closes the object (build/tu-map/bns.tsv). None of its other function starts is 16-aligned, and every
// object starts 16-aligned here, so nothing inside can begin another object. The file name is ours: no string in
// the module names a source file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 with gas.
#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Unk8013D000 {
    s16 type;                           // Mechanism.type
    s16 state;                          // Mechanism.state (initial value from unk8)
    s16 roomObj;                        // Mechanism.roomObj
    s16 unk6; // 0x06
    u16 unk8; // 0x08
} Unk8013D000;

typedef struct Arg {
    u8 pad0[0x2];
    s16 state;                          // Mechanism.state: 0 and 2 wait for Spike z >= -0x7FF (0 calls Cutscene_Request_8009B890(0) -> 1, 2 starts the boss -> 3); 1 waits for Cutscene_IsActive 0, starts the boss -> 3; 3 until zako 0 status 1 -> Cutscene_Request_8009B890(1), 4; 4 waits for the cutscene, Game_Transition 0x12 -> 5
} Arg;

extern Game D_800EC410_game;
extern s32 D_800EC2CC_playerPosZ;
extern u16 D_800E6A7E_zako0Status;

extern void Sound_StopAndUnload_800870A8(s32);
extern void Sound_StartBGM_80087534(void);
extern s32 Cutscene_IsActive_8009B880(void);
extern void Cutscene_Request_8009B890(s32);
extern void TVTower_Boss_Start_80140760(void);
extern void Game_Transition_8005D130(s32, s32, s32);

s32 Mechanism_BossEventInit_8013D000(Unk8013D000 *ev) {
    ev->unk6 = 0;
    ev->state = ev->unk8;
    return 0;
}

// Room 0x44 event: once Spike reaches z -0x7FF, state 0 plays cutscene 0 and starts the boss when it ends, state 2 starts the boss at once; when zako 0's status becomes 1 (the boss dies) it plays cutscene 1, then calls Game_Transition(0x12).
s32 Mechanism_BossEventUpdate_8013D014(Arg *ev) {
    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }

    switch (ev->state) {
    case 0:
        if (D_800EC2CC_playerPosZ >= -0x7FF) {
            Cutscene_Request_8009B890(0);
            ev->state = 1;
            Sound_StopAndUnload_800870A8(2);
        }
        break;
    case 1:
        if (Cutscene_IsActive_8009B880() == 0) {
            ev->state = 3;
            TVTower_Boss_Start_80140760();
            Sound_StartBGM_80087534();
        }
        break;
    case 2:
        if (D_800EC2CC_playerPosZ >= -0x7FF) {
            ev->state = 3;
            TVTower_Boss_Start_80140760();
        }
        break;
    case 3:
        if (D_800E6A7E_zako0Status == 1) {
            Cutscene_Request_8009B890(1);
            ev->state = 4;
            Sound_StopAndUnload_800870A8(2);
        }
        break;
    case 4:
        if (Cutscene_IsActive_8009B880() == 0) {
            ev->state = 5;
            Sound_StartBGM_80087534();
            Game_Transition_8005D130(0x12, D_800EC410_game.room, D_800EC410_game.entrance);
        }
        break;
    case 5:
        break;
    }

    return 0;
}

// No caller found in the module or main: returns mechanisms[1].state >= 4.
s32 Unused_Mechanism1StateAtLeast4_8013D174(void) {
    return D_800EC410_game.mechanisms[1].state >= 4;
}
