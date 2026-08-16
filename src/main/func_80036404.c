#include "ctx.h"

extern s32 func_80032E50(void);
extern s32 func_80033240(s32 a);

void func_80036404(void) {
    func_80033240(((func_80032E50() & 1) == 0) ? 0x16 : 0x26);
}
