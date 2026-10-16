#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct {
    u16 pointCount;                     // points in the path (copied to Zako.pathLen)
    s32 pointsOfs;                      // .ZED offset of the points (Zako.path)
} EntryE7898;

extern EntryE7898 *D_800E7898_zakoPaths;

extern Game D_800EC410_game;

void Zako_SetPath_800583DC(Zako *z, s32 pathId) {
    EntryE7898 *entry;

    entry = &D_800E7898_zakoPaths[pathId & 0xFFFF];
    z->pathLen = entry->pointCount;
    z->path = (void *)((s32)D_800EC410_game.zakoData + entry->pointsOfs);
}
