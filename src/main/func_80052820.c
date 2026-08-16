#include "ctx.h"

typedef struct {
    char pad0[0x60];
    s16 unk60;
    s16 pad62;
    s16 unk64;
    char pad66[0x94 - 0x66];
    s16 unk94;
    s16 pad96;
    s16 unk98;
    char pad9A[0xD8 - 0x9A];
    u16 unkD8;
    u8 unkDA;
} Struct80052820;

s32 func_80052820(Struct80052820 *arg0) {
    s32 rot;
    s32 newD8;
    s32 da;
    s32 negUnk60;
    s32 rotPart;

    rotPart = (s32)(arg0->unkD8 << 16);
    negUnk60 = -arg0->unk60;
    rot = rotPart >> 19;
    arg0->unk94 = (s16)((negUnk60 * rot) >> 12);
    arg0->unk98 = (s16)((-arg0->unk64 * rot) >> 12);
    da = arg0->unkDA;
    newD8 = arg0->unkD8 - da;
    arg0->unkD8 = newD8;
    return (s16)newD8 < 11;
}
