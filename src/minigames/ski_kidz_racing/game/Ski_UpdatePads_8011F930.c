#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 motor0;                          // PadSetAct(port, &motor0, 2) on a PadStateStable pad; a FindCTP1 pad gets PadSetAct(port, &unk1, 3)
    u8 pad3[5];
} E8;

extern u16 D_8014040C_options;
extern s16 D_80140438_frameCount;
extern s16 D_801404F8_padState[2];
extern s32 D_801402FC_padActAlign;
extern E8 D_80179C28_padAct[];
extern s16 func_80134EE0(s32);
extern void func_801352A0(s32, u8 *, s32);
extern s32 func_80135220(s32, s32 *);
extern s32 func_80135258(s32, s32, s32);

void Ski_UpdatePads_8011F930(void) {
    s16 i;
    s16 r;
    s16 k;

    D_80140438_frameCount++;
    D_8014040C_options &= 0xF0FF;
    for (i = 0; i < 2; i++) {
        k = i << 4;
        r = func_80134EE0(k);
        if (r < 2) {
            D_801404F8_padState[i] = 0;
        } else if (r == 2) {
            D_8014040C_options |= 0x200 << (i * 2);
            func_801352A0(k, &D_80179C28_padAct[i].unk1, 3);
            D_801404F8_padState[i] = 2;
        } else if (r == 6) {
            D_8014040C_options |= 0x100 << (i * 2);
            switch (D_801404F8_padState[i]) {
            case 0:
                if (func_80135220(k, &D_801402FC_padActAlign)) {
                    D_801404F8_padState[i] = 1;
                }
                func_801352A0(k, &D_80179C28_padAct[i].motor0, 2);
                break;
            case 1:
                if (func_80135258(k, 1, 3)) {
                    D_801404F8_padState[i] = 2;
                }
                break;
            }
        }
    }
}
