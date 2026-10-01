#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct {
    u16 unk0;
    s32 unk4;
} EntryE7898;

extern EntryE7898 *D_800E7898_zakoPaths;

extern Game D_800EC410_game;

void Zako_SetPath_800583DC(Zako *z, s32 pathId) {
    EntryE7898 *entry;

    entry = &D_800E7898_zakoPaths[pathId & 0xFFFF];
    z->pathLen = entry->unk0;
    z->path = (void *)((s32)D_800EC410_game.zakoData + entry->unk4);
}
