#include "ctx.h"
#include "ski.h"
#include "minigame_pad.h"
#include "pad.h"
#include "libpad.h"

extern u16 D_8014040C_options;
extern s16 D_80140438_frameCount;
extern s16 D_801404F8_padState[2];
extern s32 D_801402FC_padActAlign;
extern MinigamePadAct D_80179C28_padAct[];
extern s16 PadGetState(s32);
extern void PadSetAct(s32, u8 *, s32);
extern s32 PadSetActAlign(s32, s32 *);
extern s32 PadSetMainMode(s32, s32, s32);

void Ski_UpdatePads_8011F930(void) {
    s16 i;
    s16 r;
    s16 k;

    D_80140438_frameCount++;
    D_8014040C_options &= 0xF0FF;

    for (i = 0; i < 2; i++) {
        k = i << 4;
        r = PadGetState(k);
        if (r < 2) {
            D_801404F8_padState[i] = 0;
        } else if (r == PadStateFindCTP1) {
            D_8014040C_options |= 0x200 << (i * 2);
            PadSetAct(k, &D_80179C28_padAct[i].unk1, 3);
            D_801404F8_padState[i] = 2;
        } else if (r == PadStateStable) {
            D_8014040C_options |= 0x100 << (i * 2);

            switch (D_801404F8_padState[i]) {
            case 0:
                if (PadSetActAlign(k, &D_801402FC_padActAlign)) {
                    D_801404F8_padState[i] = 1;
                }

                PadSetAct(k, &D_80179C28_padAct[i].smallMotor, 2);
                break;
            case 1:
                if (PadSetMainMode(k, 1, 3)) {
                    D_801404F8_padState[i] = 2;
                }
                break;
            }
        }
    }
}
