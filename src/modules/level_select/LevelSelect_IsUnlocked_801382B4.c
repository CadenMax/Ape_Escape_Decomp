#include "ctx.h"

typedef struct { u8 unk0; u8 firstRoom; } StructPair; // index into the era table's roomIds of the level's first room: LevelSelect_Update enters it (game.room = roomIds[firstRoom])
typedef struct { StructPair pairs[4]; u8 pad; } StructA;
typedef struct { s16 pad[150]; s16 roomIds[24]; } StructB;

extern s32 Room_Stage_80010CC0(s16);
extern s32 Save_StageStatus_80096660(s8);
extern StructA D_801398F4_eraStages[];
extern StructB D_80138A00_eraTable[];
extern s8 D_80139988_unlockStages[];
extern s8 D_801399B4_finalGetStages[];

// D_80138A00_eraTable: 11 records of 0x15C bytes. From the data: char name[12]
// ("MESOZOIC", "CENOZOIC", ... "ETC"), then char rooms[24][12] (internal room
// names such as "JUNGLE1"), then s16 roomIds[24] at +0x12C, ended by -2.
// D_801398F4_eraStages: per era, byte 0 = number of levels, then {first room, room count}
// per level; pairs[k].firstRoom below is level k's first room.

// Nonzero when level `level` of era `era` may be selected: its model is drawn
// full-bright (else dimmed), and Right / R1 only move onto unlocked levels.
s32 LevelSelect_IsUnlocked_801382B4(s32 era, s32 level) {
    s32 ret;
    s32 i;

    if (Room_Stage_80010CC0(D_80138A00_eraTable[era].roomIds[D_801398F4_eraStages[era].pairs[level].firstRoom]) == 1) {
        return 1;
    }

    // D_80139988_unlockStages[era][level] / D_801399B4_finalGetStages hold level ids for main's
    // Save_StageStatus_80096660 (clear status, CLEAR_STATUS_*): eras 0-8 need the listed level's
    // status > 0; eras 9 and 10 need status 2 for every level in finalGetStages
    if (era < 9) {
        return Save_StageStatus_80096660(D_80139988_unlockStages[level + (era * 4)]) > 0;
    }

    ret = 1;
    i = 0;
    while (D_801399B4_finalGetStages[i] > 0) {
        if (Save_StageStatus_80096660(D_801399B4_finalGetStages[i]) < 2) {
            ret = 0;
            break;
        }

        i++;
    }

    return ret;
}
