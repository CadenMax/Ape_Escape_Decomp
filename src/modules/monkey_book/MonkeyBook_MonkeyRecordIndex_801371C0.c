#include "ctx.h"

typedef struct {
    u8 roomCount;                       // rooms in the level (level info table at 0x80102400)
    u8 pad[15];
} UnkA;

typedef struct {
    u16 variant;                        // MonParams.variant; 0x7B ends a room's list
    u8 pad[134];
} UnkB;

extern s16 D_801391BA_stageIdx;
extern u8 D_80139200_stageOrder[];
extern s32 Stage_FirstRoom_8009772C(s32);

s32 MonkeyBook_MonkeyRecordIndex_801371C0(s32 monkey) {
    UnkA *tblA = (UnkA *)0x80102400;
    UnkB *tblB = (UnkB *)0x80158000;
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    s32 base;
    s32 total;
    u8 idx;

    count = 0;

    for (i = 0; i < D_801391BA_stageIdx; i++) {
        idx = D_80139200_stageOrder[i];
        total = tblA[idx].roomCount;

        if (idx == 0x18) {
            for (j = 0x19; j < 0x1E; j++) {
                total += tblA[j].roomCount;
            }
        }

        base = Stage_FirstRoom_8009772C(D_80139200_stageOrder[i]);

        for (j = 0; j < total; j++) {
            for (k = 0; k < 8; k++) {
                if (tblB[(base + j) * 8 + k].variant == 0x7B) {
                    break;
                }

                count++;
            }
        }
    }

    return count + monkey;
}
