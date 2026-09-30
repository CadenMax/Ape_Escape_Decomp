#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct {
    u16 unk0;
    s32 unk4;
} EntryE7898;

extern EntryE7898 *D_800E7898;

extern Game D_800EC410_game;

void Zako_SetPath_800583DC(Zako *arg0, s32 arg1) {
    EntryE7898 *entry;

    entry = &D_800E7898[arg1 & 0xFFFF];
    arg0->pathLen = entry->unk0;
    arg0->path = (void *)((s32)D_800EC410_game.zakoData + entry->unk4);
}
