#include "ctx.h"

extern s16 D_80141BBC;
extern s32 D_80141BB8;

extern void func_8002F230(void);
extern void func_8002F260(s32);
extern void func_8002F250(void);

s32 MemCard_ThreadStop_80141AE4(void) {
    D_80141BBC = 0;
    func_8002F230();
    func_8002F260(D_80141BB8);
    func_8002F250();
    return 0;
}
