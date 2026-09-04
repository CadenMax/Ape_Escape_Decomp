#include "ctx.h"

typedef struct Thing {
    char pad0[0x24];
    s32 unk24;
    char pad28[0x2C - 0x28];
    s32 unk2C;
    char pad30[0x94 - 0x30];
    s16 unk94;
    char pad96[2];
    s16 unk98;
    s16 unk9A;
    char pad9C[2];
    s16 unk9E;
} Thing;

extern s32 func_8013E70C(Thing *);
extern s32 func_8013E73C(Thing *);

void func_8013E778(Thing *arg0) {
    if ((func_8013E70C(arg0) == 0) && (func_8013E73C(arg0) != 0)) {
        arg0->unk98 = 0;
        arg0->unk94 = 0;
        arg0->unk24 = arg0->unk9A;
        arg0->unk2C = arg0->unk9E;
    }
}
