#include "ctx.h"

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

typedef struct Context {
    char pad0[0x1C];
    s32 flag;
    char pad20[4];
    s32 x, y, z;
} Context;

typedef struct {
    u8 pad[0x2D4];
    s8 unk2D4;
    s8 unk2D5;
} Save;

extern s16 D_801391AA;
extern s16 D_801391AC;
extern s16 D_801391AE;
extern s16 D_801391B0;
extern s16 D_801391B2;
extern s16 D_801391B6;
extern s16 D_801391B8;
extern s16 D_801391BA;
extern s16 D_801391BC;
extern s16 D_801391BE;
extern s32 D_801391C0;
extern s32 D_801391C4;
extern u8 D_80139200[];
extern u8 D_80139214[];
extern u8 D_80139340[];
extern u8 D_80139468[];
extern u8 D_80139470[];
extern u8 *D_80139478;
extern Model *D_8013947C;
extern Save D_800F4410_gameHi;
extern Context D_800EC060;
extern char D_800E7980_viewMatrix[];

extern s32 Save_LevelStatus_80096660(s32);
extern s32 MonkeyBook_TotalMonkeys_80138ABC(void);
extern s32 Save_TotalMonkeysCaught_80096390(s32);
extern s32 MonkeyBook_FormatNumber3_8013734C(s16, u8 *);
extern void MonkeyBook_BuildMonkeyList_80136FF0(void);
extern void Mem_Init_8008C0FC(void);
extern u8 *Mem_Smalloc_8008C17C(s32);
extern void RoomModel_Bind_80015C54(Model *, void *);
extern void func_8002FB10(s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Room_ApplyFog_80032418(void);
extern void Matrix_Identity_8004639C(void *);

s32 MonkeyBook_Init_80136CC4(void) {
    Archive *archive = (Archive *)0x80154000;
    s32 i;
    s16 count;
    u8 key;

    D_801391AA = 0;
    if (Save_LevelStatus_80096660(0x18) > 0) {
        D_801391AA = 1;
    }
    D_801391AC = MonkeyBook_TotalMonkeys_80138ABC();
    D_801391AE = Save_TotalMonkeysCaught_80096390(0);
    MonkeyBook_FormatNumber3_8013734C(D_801391AE, D_80139468);
    if (D_801391AA != 0) {
        MonkeyBook_FormatNumber3_8013734C(D_801391AC, D_80139470);
    } else {
        D_80139470[0] = 0x7F;
        D_80139470[1] = 0x7F;
        D_80139470[2] = 0;
    }
    D_801391BC = 1;
    for (i = 1; i < 25; i++) {
        D_80139340[i] = 0;
        if (Save_LevelStatus_80096660(i) >= 2) {
            D_80139340[i] = 1;
        }
        if (Save_LevelStatus_80096660(i) > 0) {
            D_801391BC = i;
        }
    }
    D_801391B0 = 0;
    D_801391B2 = 0;
    D_801391BE = 0;
    D_801391BA = 0;
    for (i = 0; D_80139200[i] < 25; i++) {
        if (D_80139214[D_800F4410_gameHi.unk2D5 + D_800F4410_gameHi.unk2D4 * 3] == D_80139200[i]) {
            D_801391BA = i;
            break;
        }
    }
    while (D_80139200[D_801391BA] > D_801391BC) {
        D_801391BA--;
    }
    D_801391B6 = 0;
    D_801391B8 = 0x1E;
    MonkeyBook_BuildMonkeyList_80136FF0();
    Mem_Init_8008C0FC();
    count = archive->count;
    D_8013947C = (Model *)Mem_Smalloc_8008C17C(count * 32);
    for (i = 1; i <= count; i++) {
        if (((SourceEntry *)archive)[i].type == 2) {
            RoomModel_Bind_80015C54(&D_8013947C[i - 1],
                         (u32 *)archive + ((SourceEntry *)archive)[i].offset);
        }
    }
    func_8002FB10(0xA4);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060.x = 0;
    D_800EC060.y = 4096;
    D_800EC060.z = 4096;
    D_800EC060.flag = 0;
    Room_ApplyFog_80032418();
    Matrix_Identity_8004639C(D_800E7980_viewMatrix);
    D_801391C0 = 0;
    D_801391C4 = 16;
    D_80139478 = Mem_Smalloc_8008C17C(0x4800);
    return 0;
}
