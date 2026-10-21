#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern u8 D_800DFEC0_stageMonkeyStates[][24];
extern s16 D_800B3978_entryShowsHud;

extern s32 Stage_FirstRoom_8009772C(s32);
extern s32 Room_Stage_80010CC0(s32);
extern void Mechanisms_ClearSavedStates_8005ADB0(void);
extern void Stage_EnterRoom_80096794(s32);
extern void Room_EmptyStub_80084980(void);
extern void Room_EmptyStub_80050B1C(void);

s32 Room_RestoreStateOnEnter_800973C0(s32 room) {
    s16 i;
    s16 roomIdx;

    if (room == 0x45) {
        if (D_800EC410_game.transitionReq.b == 2) {
            Mechanisms_ClearSavedStates_8005ADB0();
            return 0;
        }
    }

    if (D_800EC410_game.room == 0x45 && Stage_FirstRoom_8009772C(Room_Stage_80010CC0(room)) == room) {
        if (D_800EC410_game.transitionReq.b == 2) {
            Stage_EnterRoom_80096794(room);
            return 0;
        }

        D_800B3978_entryShowsHud = 1;
    } else if (D_800EC410_game.transitionReq.b == 2) {
        D_800B3978_entryShowsHud = 0;
    } else {
        D_800B3978_entryShowsHud = 1;
    }

    roomIdx = room - Stage_FirstRoom_8009772C(Room_Stage_80010CC0(room));

    for (i = 0; i < 8; i++) {
        D_800EC410_game.savedMonkeyStates[i] = D_800DFEC0_stageMonkeyStates[roomIdx][i];
    }

    Room_EmptyStub_80084980();
    Room_EmptyStub_80050B1C();
    return 0;
}
