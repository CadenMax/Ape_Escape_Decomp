#include "ctx.h"

typedef struct {
    s16 unk00;
    u16 unk02;
    s32 unk04;
} UnkEntry800330E8;

typedef struct {
    u8 unk00[0x5C];
    u16 unk5C;
    u8 unk5E[0x16C - 0x5E];
    UnkEntry800330E8 *unk16C;
} UnkStruct800330E8;

extern UnkStruct800330E8 *D_800B4DC8_curMonkey;
extern int func_80032EA4(void);

#define MIN(a, b) ((a) < (b) ? (a) : (b))

void func_800330E8(void) {
    D_800B4DC8_curMonkey->unk5C++;
    D_800B4DC8_curMonkey->unk5C = MIN(D_800B4DC8_curMonkey->unk5C, D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk02 + 1);
}
