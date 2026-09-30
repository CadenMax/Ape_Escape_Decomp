#include "ctx.h"
#include "game.h"

extern Game D_800EC410;
extern void func_80059FC4(void);
extern void func_80059B74(void);

void func_80059B28(void) {
    if (!(D_800EC410.unk8100 & 6)) {
        func_80059FC4();
    }
    func_80059B74();
}
