#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
    u32 unk4;
} AnimEntry;

typedef struct Player {
    char pad0[0x5C];
    u16 unk5C;
    char pad5E[0x78 - 0x5E];
    u8 unk78;
    char pad79[0x96 - 0x79];
    s16 unk96;
    char pad98[0x16C - 0x98];
    AnimEntry *unk16C;
} Player;

extern Player *D_800B4DC8_curMonkey;
extern AnimEntry D_800AEA20_monkeyActionInfo[];
extern int func_80032EA4(void);

void func_800331D0(void) {
    Player *p;
    int idx;

    idx = func_80032EA4();
    p = D_800B4DC8_curMonkey;
    p->unk5C = p->unk16C[idx].unk0;
    if (((D_800AEA20_monkeyActionInfo[p->unk78].unk4 >> 2) & 1) == 0) {
        p->unk96 = 0;
    }
}
