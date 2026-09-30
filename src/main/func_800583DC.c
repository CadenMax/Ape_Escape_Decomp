#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 unk0;
    s32 unk4;
} EntryE7898;

extern EntryE7898 *D_800E7898;

typedef struct {
    char pad[0x824C];
    s32 unk824C;
} Struct800EC410;

extern Struct800EC410 D_800EC410;

void func_800583DC(Zako *arg0, s32 arg1) {
    EntryE7898 *entry;

    entry = &D_800E7898[arg1 & 0xFFFF];
    arg0->pathLen = entry->unk0;
    arg0->path = (void *)(D_800EC410.unk824C + entry->unk4);
}
