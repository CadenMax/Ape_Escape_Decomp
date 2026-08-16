#include "ctx.h"

typedef struct {
    char pad0[0x60];
    s16 unk60;
    char pad62[2];
    s16 unk64;
    char pad66[0x2E];
    s16 unk94;
    char pad96[2];
    s16 unk98;
} Struct56220;

void func_80056220(Struct56220 *arg0, s16 arg1) {
    arg0->unk94 = (arg0->unk60 * arg1) >> 12;
    arg0->unk98 = (arg0->unk64 * arg1) >> 12;
}
