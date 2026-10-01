#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3[5];
} E8;

extern u16 D_800BCE06_playerFlags;
extern s16 D_800BCF28_padState[2];
extern s32 D_800BCD50_padActAlign;
extern E8 D_8016A468_padAct[];
extern s16 func_801293C0(s32);
extern void func_80129780(s32, u8 *, s32);
extern s32 func_80129700(s32, s32 *);
extern s32 func_80129738(s32, s32, s32);

void Boxing_PollPads_80113448(void) {
    s16 i;
    s16 r;
    s16 k;

    D_800BCE06_playerFlags &= 0xF0FF;
    for (i = 0; i < 2; i++) {
        k = i << 4;
        r = func_801293C0(k);
        if (r < 2) {
            D_800BCF28_padState[i] = 0;
        } else if (r == 2) {
            D_800BCE06_playerFlags |= 0x200 << (i * 2);
            func_80129780(k, &D_8016A468_padAct[i].unk1, 3);
            D_800BCF28_padState[i] = 2;
        } else if (r == 6) {
            D_800BCE06_playerFlags |= 0x100 << (i * 2);
            switch (D_800BCF28_padState[i]) {
            case 0:
                if (func_80129700(k, &D_800BCD50_padActAlign)) {
                    D_800BCF28_padState[i] = 1;
                }
                func_80129780(k, &D_8016A468_padAct[i].unk2, 2);
                break;
            case 1:
                if (func_80129738(k, 1, 3)) {
                    D_800BCF28_padState[i] = 2;
                }
                break;
            }
        }
    }
}
