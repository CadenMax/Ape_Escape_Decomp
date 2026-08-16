#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    void *unk4;
} Struct8005C9D4;

extern void func_8007D338(Struct8005C9D4 *arg0);
extern s32 D_800B00EC;
extern s32 D_800B0254;

void func_8005C9D4(void) {
    Struct8005C9D4 sp10;

    sp10.unk0 = 0x14;
    sp10.unk2 = 0x46;
    sp10.unk4 = &D_800B00EC;
    func_8007D338(&sp10);
    sp10.unk0 = 0x10E;
    sp10.unk2 = 0xBE;
    sp10.unk4 = &D_800B0254;
    func_8007D338(&sp10);
}
