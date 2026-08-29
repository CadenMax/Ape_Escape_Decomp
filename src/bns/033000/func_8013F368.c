#include "ctx.h"

typedef struct {
    s32 unk00;
    s32 unk04;
} Struct8013F300;

typedef struct {
    u8 pad[0xB4];
    s32 unkB4;
} Struct8013F368;

extern void func_8013F300(Struct8013F368 *arg0, Struct8013F300 *arg1);
extern s32 func_80058344(Struct8013F368 *arg0, Struct8013F300 *arg1, s32 arg2);

void func_8013F368(Struct8013F368 *arg0) {
    Struct8013F300 sp10;

    func_8013F300(arg0, &sp10);
    arg0->unkB4 = func_80058344(arg0, &sp10, 0xC8);
}
