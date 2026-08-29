#include "ctx.h"

typedef struct Unk80142C40 {
    s8 unk00[0x5C];
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s8 unk68[0x20];
} Unk80142C40;

extern Unk80142C40 D_80142C40[16];
extern void func_8013F618(void);
extern s32 func_800575A8(void *);
extern void func_80052058(Unk80142C40 *, s32);
extern void func_800520C8(Unk80142C40 *, s32);

void func_8013F380(void) {
    s32 i;
    s16 scale;
    s16 mode;

    if (func_800575A8(&func_8013F618) == 1) {
        i = 0;
        scale = 0x1000;
        mode = 3;
        for (; i < 0x10; i++) {
            func_80052058(&D_80142C40[i], 0xB5);
            func_800520C8(&D_80142C40[i], 0xB5);
            D_80142C40[i].unk5C = 0;
            D_80142C40[i].unk62 = 0;
            D_80142C40[i].unk60 = 0;
            D_80142C40[i].unk64 = scale;
            D_80142C40[i].unk66 = mode;
        }
    }
}
