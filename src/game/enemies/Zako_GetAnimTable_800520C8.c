#include "ctx.h"
#include "game.h"

typedef struct StructE7894 {
    u8 pad0[0x1C];
    s32 animOfs;                        // .ZED offset of this type's animation block (u16 count, a second u16, then count {start, end} pairs)
} StructE7894;

typedef struct Struct520C8 {
    u8 pad0[0x18];
    s32 animData;
} Struct520C8;

extern StructE7894 *D_800E7894_zakoSpawnPoints;
extern Game D_800EC410_game;
extern s32 Zako_FindEntryByType_80052008(s32);

s32 Zako_GetAnimTable_800520C8(Struct520C8 *obj, s32 type) {
    StructE7894 *table;
    s32 idx;
    u16 *p;
    u16 *q;

    table = D_800E7894_zakoSpawnPoints;
    idx = Zako_FindEntryByType_80052008(type);
    if (idx == -1) {
        return 0;
    }

    p = (u16 *)((s32)D_800EC410_game.zakoData + table[idx].animOfs);
    q = p + 2;
    obj->animData = (s32)(q + (*p * 2));
    return (s32)q;
}
