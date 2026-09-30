#include "ctx.h"
#include "pad.h"


extern s16 D_8013AF8E_fadeState;
extern s32 D_800E5548_padRepeat;
extern s32 D_8013F2B8_transferRow;
extern Pad D_800E53E0_pad;
extern s16 D_8013F614_counts[];

extern void Sound_PlaySE_800878D0(s32);
extern void MemCard_PocketSetState_8013CD3C(s32, s32);

s32 MemCard_PocketTransferInput_8013E32C(void) {
    s16 temp_s0;
    s32 flags;

    temp_s0 = D_8013AF8E_fadeState;
    if (temp_s0 != 1) {
        return 0;
    }

    if (D_800E5548_padRepeat == 0x1000) {
        Sound_PlaySE_800878D0(0);
        D_8013F2B8_transferRow -= 1;
        if (D_8013F2B8_transferRow < 0) {
            D_8013F2B8_transferRow = temp_s0;
        }
    }
    if (D_800E5548_padRepeat == 0x4000) {
        Sound_PlaySE_800878D0(0);
        D_8013F2B8_transferRow += 1;
        if (D_8013F2B8_transferRow >= 2) {
            D_8013F2B8_transferRow = 0;
        }
    }

    flags = D_800E53E0_pad.changed & D_800E53E0_pad.held;
    if (flags & 0x800) {
        Sound_PlaySE_800878D0(1);
        return 1;
    }
    if (flags & 0x20) {
        Sound_PlaySE_800878D0(3);
        if (D_8013F2B8_transferRow == 0) {
            if (D_8013F614_counts[0] > D_8013F614_counts[6]) {
                MemCard_PocketSetState_8013CD3C(0x1F, 0);
            } else {
                MemCard_PocketSetState_8013CD3C(0x31, 0);
            }
        } else {
            MemCard_PocketSetState_8013CD3C(0x28, 0);
        }
    }
    return 0;
}
