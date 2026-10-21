#include "ctx.h"

typedef struct {
    u16 variant;                        // MonParams.variant; 0x7B ends a room's list
    u8 pad[0x86];
} Obj;

typedef struct {
    s16 active;
    u16 id;
    Obj *ptr;
} Slot;

typedef struct {
    u8 count;
    u8 pad[15];
} Stage;

extern s16 D_801391B0_cursor;
extern s16 D_801391B2_nextMonkey;
extern s16 D_801391B4_monkeyCount;
extern s16 D_801391BA_stageIdx;
extern u8 D_80139200_stageOrder[];
extern Slot D_80139368_monkeyList[];
extern s32 Stage_FirstRoom_8009772C(s32);
extern u8 *Save_GetRoomMonkeyStates_80096384(void);

s32 MonkeyBook_BuildMonkeyList_80136FF0(void) {
    Obj *base;
    Stage *lv;
    u8 *types;
    s32 first;
    s32 n;
    s32 i, j, k;
    s32 id;

    D_801391B0_cursor = 0;
    D_801391B2_nextMonkey = 0;
    D_801391B4_monkeyCount = 0;

    for (i = 0; i < 32; i++) {
        D_80139368_monkeyList[i].ptr = 0;
        D_80139368_monkeyList[i].active = 0;
        D_80139368_monkeyList[i].id = 0;
    }

    lv = (Stage *)0x80102400;
    id = D_80139200_stageOrder[D_801391BA_stageIdx];
    n = lv[id].count;

    if (id == 0x18) {
        for (i = 0x19; i < 0x1E; i++) {
            n += lv[i].count;
        }
    }

    base = (Obj *)0x80158000;
    first = Stage_FirstRoom_8009772C(D_80139200_stageOrder[D_801391BA_stageIdx]);
    types = Save_GetRoomMonkeyStates_80096384();

    for (i = 0; i < n; i++) {
        for (j = 0; j < 8; j++) {
            k = (first + i) * 8 + j;
            if (base[k].variant == 0x7B) {
                break;
            }

            if ((u8)(types[k] - 2) < 2) {
                D_80139368_monkeyList[D_801391B4_monkeyCount].active = 1;
            }

            D_80139368_monkeyList[D_801391B4_monkeyCount].id = base[k].variant;
            D_80139368_monkeyList[D_801391B4_monkeyCount].ptr = &base[k];

            if (++D_801391B4_monkeyCount >= 0x19) {
                D_801391B4_monkeyCount = 0x18;
            }
        }
    }

    return 0;
}
