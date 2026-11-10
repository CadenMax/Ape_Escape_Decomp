#include "ctx.h"
#include "minigame_pad.h"
#include "libpad.h"
#include "boxing.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
// The actuator align table PadSetActAlign reads (6 bytes).
u8 D_80135C54_padActAlign[6] = { 0, 1, 0xFF, 0xFF, 0xFF, 0xFF };

// Data other files use too (declared in their headers), defined in the file that owns it.
// [1] is also D_80135E2E_padStateP2.
s16 D_80135E2C_padState[2] = { 0 };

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
                if (PadSetActAlign(k, D_80135C54_padActAlign)) {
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
