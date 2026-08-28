#include "ctx.h"

typedef struct Unk8013F124 {
    char unk00[0x5C];
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    char unk68[0x20];
} Unk8013F124;

extern Unk8013F124 D_80145280[20];
extern void func_8013F4B4(void);
extern s32 func_800575A8(void *);
extern void func_80052058(Unk8013F124 *, s32);
extern void func_800520C8(Unk8013F124 *, s32);

void func_8013F124(void) {
    s32 mode;
    s32 i;
    s16 scale;
    s16 flag;

    if (func_800575A8(func_8013F4B4) == 1) {
        i = 0;
        scale = 0x1000;
        flag = 3;
        do {
            mode = (i & 1) + 0xA1;
            func_80052058(&D_80145280[i], mode);
            func_800520C8(&D_80145280[i], mode);
            D_80145280[i].unk5C = 0;
            D_80145280[i].unk62 = 0;
            D_80145280[i].unk60 = 0;
            D_80145280[i].unk64 = scale;
            D_80145280[i].unk66 = flag;
            i++;
        } while (i < 20);
    }
}
