#include "ctx.h"
#include "roomgrid.h"

typedef struct SourceEntry {
    u16 offset;
    u8 type, pad;
} SourceEntry;

typedef struct Archive {
    u8 count;
    char pad[3];
    SourceEntry entries[1];
} Archive;

typedef struct Model {
    char data[32];
} Model;

typedef struct {
    u8 pad[0x2D4];
    s8 selEra;                          // Game.selEra (level-select cursor)
    s8 selStage;                        // Game.selStage
} Save;

extern s16 D_801391AA_showTotal;
extern s16 D_801391AC_totalMonkeys;
extern s16 D_801391AE_caughtMonkeys;
extern s16 D_801391B0_cursor;
extern s16 D_801391B2_nextMonkey;
extern s16 D_801391B6_fadeState;
extern s16 D_801391B8_fadeLevel;
extern s16 D_801391BA_stageIdx;
extern s16 D_801391BC_furthestStage;
extern s16 D_801391BE_stageSlide;
extern s32 D_801391C0_spinAngle;
extern s32 D_801391C4_spinSpeed;
extern u8 D_80139200_stageOrder[];
extern u8 D_80139214_selToStage[];
extern u8 D_80139340_stageAllCaught[]; // [level] = 1 when Save_StageStatus >= 2 (levels 1-24; see Stage_UpdateClearStatus_80097CDC for when 2 is set)
extern u8 D_80139468_caughtDigits[];
extern u8 D_80139470_totalDigits[];
extern u8 *D_80139478_monkeyData;
extern Model *D_8013947C_models;
extern Save D_800F4410_gameHi;
extern char D_800E7980_viewMatrix[];

extern s32 Save_StageStatus_80096660(s32);
extern s32 MonkeyBook_TotalMonkeys_80138ABC(void);
extern s32 Save_TotalMonkeysCaught_80096390(s32);
extern s32 MonkeyBook_FormatNumber3_8013734C(s16, u8 *);
extern void MonkeyBook_BuildMonkeyList_80136FF0(void);
extern void Mem_Init_8008C0FC(void);
extern u8 *Mem_Smalloc_8008C17C(s32);
extern void RoomModel_Bind_80015C54(Model *, void *);
extern void SetGeomScreen(s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Room_ApplyFog_80032418(void);
extern void Matrix_Identity_8004639C(void *);

s32 MonkeyBook_Init_80136CC4(void) {
    Archive *archive = (Archive *)0x80154000;
    s32 i;
    s16 count;
    u8 key;

    D_801391AA_showTotal = 0;

    if (Save_StageStatus_80096660(0x18) > 0) {
        D_801391AA_showTotal = 1;
    }

    D_801391AC_totalMonkeys = MonkeyBook_TotalMonkeys_80138ABC();
    D_801391AE_caughtMonkeys = Save_TotalMonkeysCaught_80096390(0);
    MonkeyBook_FormatNumber3_8013734C(D_801391AE_caughtMonkeys, D_80139468_caughtDigits);

    if (D_801391AA_showTotal != 0) {
        MonkeyBook_FormatNumber3_8013734C(D_801391AC_totalMonkeys, D_80139470_totalDigits);
    } else {
        D_80139470_totalDigits[0] = 0x7F;
        D_80139470_totalDigits[1] = 0x7F;
        D_80139470_totalDigits[2] = 0;
    }

    D_801391BC_furthestStage = 1;

    for (i = 1; i < 25; i++) {
        D_80139340_stageAllCaught[i] = 0;

        if (Save_StageStatus_80096660(i) >= 2) {
            D_80139340_stageAllCaught[i] = 1;
        }

        if (Save_StageStatus_80096660(i) > 0) {
            D_801391BC_furthestStage = i;
        }
    }

    D_801391B0_cursor = 0;
    D_801391B2_nextMonkey = 0;
    D_801391BE_stageSlide = 0;
    D_801391BA_stageIdx = 0;

    for (i = 0; D_80139200_stageOrder[i] < 25; i++) {
        if (D_80139214_selToStage[D_800F4410_gameHi.selStage + D_800F4410_gameHi.selEra * 3] == D_80139200_stageOrder[i]) {
            D_801391BA_stageIdx = i;
            break;
        }
    }
    while (D_80139200_stageOrder[D_801391BA_stageIdx] > D_801391BC_furthestStage) {
        D_801391BA_stageIdx--;
    }

    D_801391B6_fadeState = 0;
    D_801391B8_fadeLevel = 0x1E;
    MonkeyBook_BuildMonkeyList_80136FF0();
    Mem_Init_8008C0FC();
    count = archive->count;
    D_8013947C_models = (Model *)Mem_Smalloc_8008C17C(count * 32);

    for (i = 1; i <= count; i++) {
        if (((SourceEntry *)archive)[i].type == 2) {
            RoomModel_Bind_80015C54(&D_8013947C_models[i - 1],
                         (u32 *)archive + ((SourceEntry *)archive)[i].offset);
        }
    }

    SetGeomScreen(0xA4);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060_roomGrid.fogScale = 0;
    D_800EC060_roomGrid.fogStart = 4096;
    D_800EC060_roomGrid.modelFarZ = 4096;
    *(s32 *)&D_800EC060_roomGrid.fogColour = 0;
    Room_ApplyFog_80032418();
    Matrix_Identity_8004639C(D_800E7980_viewMatrix);
    D_801391C0_spinAngle = 0;
    D_801391C4_spinSpeed = 16;
    D_80139478_monkeyData = Mem_Smalloc_8008C17C(0x4800);
    return 0;
}
