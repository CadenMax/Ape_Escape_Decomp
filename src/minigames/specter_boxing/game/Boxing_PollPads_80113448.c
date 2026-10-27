#include "ctx.h"
#include "minigame_pad.h"
#include "libpad.h"

extern u16 D_80135D0A_playerFlags;
extern s16 D_80135E2C_padState[2];
extern s32 D_80135C54_padActAlign;
extern MinigamePadAct D_8016A468_padAct[];
extern s16 PadGetState(s32);
extern void PadSetAct(s32, u8 *, s32);
extern s32 PadSetActAlign(s32, s32 *);
extern s32 PadSetMainMode(s32, s32, s32);

void Boxing_PollPads_80113448(void) {
    s16 i;
    s16 r;
    s16 k;

    D_80135D0A_playerFlags &= 0xF0FF;

    for (i = 0; i < 2; i++) {
        k = i << 4;
        r = PadGetState(k);
        if (r < 2) {
            D_80135E2C_padState[i] = 0;
        } else if (r == PadStateFindCTP1) {
            D_80135D0A_playerFlags |= 0x200 << (i * 2);
            PadSetAct(k, &D_8016A468_padAct[i].unk1, 3);
            D_80135E2C_padState[i] = 2;
        } else if (r == PadStateStable) {
            D_80135D0A_playerFlags |= 0x100 << (i * 2);

            switch (D_80135E2C_padState[i]) {
            case 0:
                if (PadSetActAlign(k, &D_80135C54_padActAlign)) {
                    D_80135E2C_padState[i] = 1;
                }

                PadSetAct(k, &D_8016A468_padAct[i].smallMotor, 2);
                break;
            case 1:
                if (PadSetMainMode(k, 1, 3)) {
                    D_80135E2C_padState[i] = 2;
                }
                break;
            }
        }
    }
}
