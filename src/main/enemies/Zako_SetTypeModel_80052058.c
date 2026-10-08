#include "ctx.h"
#include "game.h"

typedef struct {
    u8 unk0[0x18];
    s32 modelOfs;                       // .ZED offset of this type's model data
    s32 unk1C;
} StructE7894;

extern StructE7894 *D_800E7894_zakoSpawnPoints;
extern Game D_800EC410_game;

extern s32 Zako_FindEntryByType_80052008(s32);
extern void Model_BindAuto_80015BC0(s32, s32);

void Zako_SetTypeModel_80052058(s32 model, s32 type) {
    StructE7894 *table;
    s32 idx;

    table = D_800E7894_zakoSpawnPoints;
    idx = Zako_FindEntryByType_80052008(type);
    if (idx != -1) {
        Model_BindAuto_80015BC0(model, (s32)D_800EC410_game.zakoData + table[idx].modelOfs);
    }
}
