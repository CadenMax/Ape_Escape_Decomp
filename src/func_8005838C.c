#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct8005838C;

extern void func_8005815C(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5, s32 arg6);

void func_8005838C(s32 arg0, Struct8005838C *arg1, s16 arg2, s16 arg3) {
    func_8005815C(arg0, arg2, arg1->unk0, arg1->unk2, arg1->unk4, 0x800, arg3);
}
