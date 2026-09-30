#include "ctx.h"

typedef struct {
    s32 unk0;
    u32 unk4;
} UnkAEC94;

extern s16 D_800EC38A;
extern UnkAEC94 D_800AEC94[];
extern u16 Monkey_Rand_80032E50(void);
extern s32 Monkey_TryAttack_8003712C(s32 arg0);

s32 Monkey_PickRunAttack_80037440(void) {
    s32 index;
    s32 i;

    if (D_800EC38A != 0) {
        return 0x64;
    }
    for (i = 0; i < 0xC; i++) {
        index = Monkey_Rand_80032E50() & 7;
        if (((D_800AEC94[index].unk4 >> 1) & 1) != 0) {
            if (Monkey_TryAttack_8003712C(index) != 0) {
                return index;
            }
        }
    }
    return 0x64;
}
