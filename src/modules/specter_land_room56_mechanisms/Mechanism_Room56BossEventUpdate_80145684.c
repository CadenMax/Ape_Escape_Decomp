#include "ctx.h"
#include "game.h"

typedef struct Arg {
    u8 pad0[0x2];
    s16 state;                          // Mechanism.state
} Arg;

extern Game D_800EC410_game;
extern u16 D_800E6A7E_zako0Status;

extern void Sound_StopAndUnload_800870A8(s32);
extern s32 Cutscene_IsActive_8009B880(void);
extern void Cutscene_Request_8009B890(s32);
extern void SpecterLand_Room56Boss_StartFight_80140A20(void);
extern void Game_Transition_8005D130(s32, s32, s32);

// Room 0x56 event: starts the boss fight at once, then cutscene 0xB once D_800E6A7E_zako0Status is 1, then Game_Transition(0x12).
s32 Mechanism_Room56BossEventUpdate_80145684(Arg *ev) {
    switch (ev->state) {
    case 0:
    case 2:
        ev->state = 3;
        SpecterLand_Room56Boss_StartFight_80140A20();
        break;
    case 3:
        if (D_800E6A7E_zako0Status == 1) {
            ev->state = 4;
            Sound_StopAndUnload_800870A8(2);
            Cutscene_Request_8009B890(0xB);
        }
        break;
    case 4:
        if (Cutscene_IsActive_8009B880() == 0) {
            ev->state = 5;
            Game_Transition_8005D130(0x12, D_800EC410_game.room, D_800EC410_game.entrance);
        }
        break;
    case 1:
    case 5:
        break;
    }

    return 0;
}
