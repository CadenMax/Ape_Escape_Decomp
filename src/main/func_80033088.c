#include "ctx.h"

typedef struct Struct800B4DC8 {
    char pad[0x24C];
    u32 unk24C;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern void func_80072078(void *);
extern void func_8007CE24(void *);

s32 func_80033088(void) {
    Struct800B4DC8 *sp;
    u32 flags;
    s32 ret;

    sp = D_800B4DC8_curMonkey;
    flags = sp->unk24C;
    if (((flags >> 1) & 1) == 0) {
        ret = 0;
    } else {
        sp->unk24C = flags & ~2;
        func_80072078((u8 *)sp + 0x24);
        func_8007CE24((u8 *)sp + 0x1C);
        ret = 1;
    }
    return ret;
}
