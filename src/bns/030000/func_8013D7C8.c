#include "ctx.h"

typedef struct Unk8013F2A0 {
    u8 unk0[0xC];
    s16 unkC;
    u8 unkE[6];
} Unk8013F2A0;

extern Unk8013F2A0 D_8013F2A0[];
extern u8 D_8013F340[];

extern void func_8013D660(s32 arg0, u8 *arg1, s32 arg2);
extern void Zako_AddFrameHook_800575A8(void *arg0);
extern void func_8013DA94(void);

void func_8013D7C8(s32 arg0) {
    s32 i;

    func_8013D660(arg0, D_8013F340, 0x83);

    for (i = 7; i >= 0; i--) {
        D_8013F2A0[i].unkC = 0;
    }

    Zako_AddFrameHook_800575A8(&func_8013DA94);
}
