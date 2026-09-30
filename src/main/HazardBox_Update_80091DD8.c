#include "ctx.h"

typedef struct {
    char pad[8];
    s16 unk8;
    char unkA[0x80];
} Struct80091DD8;

extern void Gimmick_HazardBox_80091E04(s16, char *, s32);

s32 HazardBox_Update_80091DD8(Struct80091DD8 *arg0) {
    Gimmick_HazardBox_80091E04(arg0->unk8, arg0->unkA, 0x80);
    return 0;
}
