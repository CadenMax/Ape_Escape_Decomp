#include "ctx.h"

typedef struct UnkStructE4 {
    u8 unk00[0xE4];
} UnkStructE4;

extern UnkStructE4 D_800E6A20_zako[];

extern s16 func_800569E4(s16 arg0, s32 arg1);
extern void func_80056B04(UnkStructE4 *arg0, s32 arg1, s16 arg2);

UnkStructE4 *func_80056BE4(s16 arg0, s32 arg1, s16 arg2) {
    s16 index;
    UnkStructE4 *entry;

    index = func_800569E4(arg0, 0);
    if (index == -1) {
        return (UnkStructE4 *)0;
    }
    entry = &D_800E6A20_zako[index];
    func_80056B04(entry, arg1, arg2);
    return entry;
}
