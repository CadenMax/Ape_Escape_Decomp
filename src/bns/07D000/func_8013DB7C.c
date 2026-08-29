#include "ctx.h"

typedef struct SubStruct8013DB7C {
    s32 unk00;
} SubStruct8013DB7C;

typedef struct Struct8013DB7C {
    char unk00[0x60];
    /* 0x60 */ SubStruct8013DB7C unk60;
    char unk64[0x14];
    /* 0x78 */ void *unk78;
} Struct8013DB7C;

extern u8 D_80141AA4[];

extern void func_800702E4(void *arg0, u8 *arg1, s32 arg2, s32 arg3, SubStruct8013DB7C *arg4);

void func_8013DB7C(Struct8013DB7C *arg0) {
    void *tmp = arg0->unk78;
    func_800702E4(tmp, D_80141AA4, 1, 0, &arg0->unk60);
}
