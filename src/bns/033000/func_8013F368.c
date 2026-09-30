#include "ctx.h"
#include "zako.h"

typedef struct {
    s32 unk00;
    s32 unk04;
} Struct8013F300;

extern void func_8013F300(Zako *arg0, Struct8013F300 *arg1);
extern s32 func_80058344(Zako *arg0, Struct8013F300 *arg1, s32 arg2);

void func_8013F368(Zako *arg0) {
    Struct8013F300 sp10;

    func_8013F300(arg0, &sp10);
    arg0->hit[0] = func_80058344(arg0, &sp10, 0xC8);
}
