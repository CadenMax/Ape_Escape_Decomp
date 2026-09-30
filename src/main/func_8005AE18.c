#include "ctx.h"
#include "game.h"

typedef struct SpawnEntry {
    s16 unk0;
    u8 pad2[0x6];
    u16 unk8;
    u8 padA[0xE];
} Ent;

typedef struct Row {
    s16 unk0;
    u8 pad2[0x2];
    s16 unk4;
    u8 pad6[0x2];
} Row;

extern Game D_800EC410;

extern void func_8005B150(s32, Ent *);

s32 func_8005AE18(void) {
    Row *row;
    s32 i;
    s32 j;
    s32 k;

    if (D_800EC410.level == 0x20) {
        return 0;
    }
    for (i = 0; i < D_800EC410.spawnGroupCount; i++) {
        row = &((Row *)D_800EC410.spawnGroups)[i];
        for (j = 0; j < row->unk0; j++) {
            k = row->unk4 + j;
            switch (D_800EC410.spawnEntries[k].unk0) {
            case 2:
                if (D_800EC410.spawnEntries[k].unk8 >= 0x37 && D_800EC410.spawnEntries[k].unk8 <= 0x3A) {
                    break;
                }
                /* fallthrough */
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 9:
            case 10:
            case 12:
            case 13:
            case 14:
            case 23:
            case 24:
            case 32:
            case 33:
            case 34:
            case 35:
            case 37:
            case 39:
            case 41:
            case 42:
            case 45:
            case 46:
            case 47:
            case 48:
            case 50:
                func_8005B150(k, &D_800EC410.spawnEntries[k]);
                break;
            }
        }
    }
    return 0;
}
