#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Pair;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
} Sub;

extern Game D_800EC410_game;
extern Sub D_800E7940_rideCar;
extern Pair D_800B4E70;
extern Pair D_801434C0_rollSEA;
extern Pair D_801434C4_rollSEB;
extern Pair D_801434C8_boardSE;
extern s16 D_801434CC_crashed;
extern s16 D_801434CE_crashPitch;
extern s16 D_801434D0_crashRoll;
extern s16 D_801434D2_noHop;

extern s32 Sound_FindLoopHandle_80088358(s32);
extern s32 Sound_PlayLoopedTracked_80088590(s32, s32);
extern void SpecterLand_RideReadMarkers_801409E8(RoomObj *, s32 *, Sub *, void *);

// Kind-13 room object setup (from RoomObjs_Init). Rooms 0x49, 0x4A and 0x4B (entrance 0) start already riding. Clears the ride state block D_800E7940_rideCar and reads the 'P'/'S'/'E' markers.
s32 SpecterLand_RideInit_8013FC00(s32 objIdx) {
    s16 handle;

    if (D_800EC410_game.exitReason.b == 1) {
        D_801434C0_rollSEA.unk0 = -1;
        D_801434C0_rollSEA.unk2 = 0;
        D_801434C4_rollSEB.unk0 = -1;
        D_801434C4_rollSEB.unk2 = 0;
        D_800B4E70.unk0 = 0x1000;
        D_800B4E70.unk2 = 0x1000;
        D_800E7940_rideCar.unk34 = 0;
        D_800E7940_rideCar.unk38 = 0;
    } else {
        handle = Sound_FindLoopHandle_80088358(0x50AD);
        D_801434C0_rollSEA.unk0 = handle;
        if (handle >= 0) {
            D_801434C0_rollSEA.unk2 = 1;
        } else {
            D_801434C0_rollSEA.unk2 = 0;
        }
        handle = Sound_FindLoopHandle_80088358(0x50AE);
        D_801434C4_rollSEB.unk0 = handle;
        if (handle >= 0) {
            D_801434C4_rollSEB.unk2 = 1;
        } else {
            D_801434C4_rollSEB.unk2 = 0;
        }
    }
    D_801434C8_boardSE.unk0 = -1;
    D_801434C8_boardSE.unk2 = 0;
    if ((D_800EC410_game.room == 0x49) || (D_800EC410_game.room == 0x4A) ||
        ((D_800EC410_game.room == 0x4B) && (D_800EC410_game.entrance == 0))) {
        D_800EC410_game.playerMode = 2;
        if (D_801434C0_rollSEA.unk0 < 0) {
            D_801434C0_rollSEA.unk0 = Sound_PlayLoopedTracked_80088590(0, 0x50AD);
            D_801434C0_rollSEA.unk2 = 1;
        }
        if (D_801434C4_rollSEB.unk0 < 0) {
            D_801434C4_rollSEB.unk0 = Sound_PlayLoopedTracked_80088590(0, 0x50AE);
            D_801434C4_rollSEB.unk2 = 1;
        }
    }
    D_801434CC_crashed = 0;
    D_801434CE_crashPitch = 0;
    D_800EC410_game.roomObjs[objIdx].unk32 = D_800EC410_game.roomObjs[objIdx].phase;
    D_801434D0_crashRoll = 0;
    D_800EC410_game.roomObjs[objIdx].unk34 = 0;
    D_801434D2_noHop = 0;
    D_800EC410_game.roomObjs[objIdx].unk36 = 0;
    D_800E7940_rideCar.unk0 = 0;
    D_800E7940_rideCar.unk8 = 0;
    D_800E7940_rideCar.unk4 = 0;
    D_800E7940_rideCar.unkC = 0;
    D_800E7940_rideCar.unk14 = 0;
    D_800E7940_rideCar.unk10 = 0;
    D_800E7940_rideCar.unk18 = 0;
    D_800E7940_rideCar.unk2C = 0;
    D_800E7940_rideCar.unk30 = 0xFFFF;
    D_800E7940_rideCar.unk1C = -1;
    SpecterLand_RideReadMarkers_801409E8(&D_800EC410_game.roomObjs[objIdx], &D_800E7940_rideCar.unk20, &D_800E7940_rideCar, (u8 *)&D_800EC410_game + 0x8000);
    return 0;
}
