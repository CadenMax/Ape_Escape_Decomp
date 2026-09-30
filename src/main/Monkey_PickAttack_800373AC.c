#include "ctx.h"

typedef struct Unk800AEC94 {
    s32 unk0;
    u32 unk4;
} Unk800AEC94;

extern s16 D_800EC38A;
extern Unk800AEC94 D_800AEC94[];
extern u16 Monkey_Rand_80032E50(void);
extern s32 Monkey_TryAttack_8003712C(s32);

s32 Monkey_PickAttack_800373AC(void) {
    s32 i;
    s32 idx;

    if (D_800EC38A != 0) {
        return 0x64;
    }

    for (i = 0; i < 0xC; i++) {
        idx = Monkey_Rand_80032E50() & 7;
        if ((D_800AEC94[idx].unk4 & 1) && (Monkey_TryAttack_8003712C(idx) != 0)) {
            return idx;
        }
    }
    return 0x64;
}
