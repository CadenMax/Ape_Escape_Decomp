#include "ctx.h"
#include "pad.h"


extern s16 D_8013C5F0_buttonPressTimers[];
extern Pad D_800E53E0_pad;
extern u8 D_8013C5E0_name[];
extern u8 D_8013C570_charGrid[];
extern s16 D_8013C5C8_gridCursor;
extern s16 D_8013C5CA_namePos;
extern s16 D_8013C5CC_charPage;
extern s16 D_8013C5CE_pageBase;
extern s16 D_8013C5D0_pageSize;
extern s16 D_8013C5D2_pageColumns;
extern s16 D_8013C560_nameLabelShown[];
extern s32 D_800E5548_padRepeat;

extern void Sound_PlaySE_800878D0(s32);

s32 CardMenu_NameEntryInput_8013B6E4(void) {
    s32 i;
    s32 m;

    for (i = 0; i < 5; i++) {
        if (D_8013C5F0_buttonPressTimers[i] > 0) {
            D_8013C5F0_buttonPressTimers[i]--;
        } else {
            D_8013C5F0_buttonPressTimers[i] = 0;
        }
    }

    m = D_800E53E0_pad.changed & D_800E53E0_pad.held;
    if (m & 0x800) {
        Sound_PlaySE_800878D0(2);
        return 1;
    }

    if (m & 0x60) {
        Sound_PlaySE_800878D0(3);
        D_8013C5E0_name[D_8013C5CA_namePos] = D_8013C570_charGrid[D_8013C5C8_gridCursor + D_8013C5CE_pageBase];

        if (++D_8013C5CA_namePos >= 5) {
            D_8013C5CA_namePos = 4;
        }

        if (D_800E53E0_pad.changed & D_800E53E0_pad.held & 0x20) {
            D_8013C5F0_buttonPressTimers[1] = 4;
        } else {
            D_8013C5F0_buttonPressTimers[0] = 4;
        }
    } else if (m & 0x80) {
        Sound_PlaySE_800878D0(1);
        D_8013C5E0_name[D_8013C5CA_namePos] = 0xEF;

        if (--D_8013C5CA_namePos < 0) {
            D_8013C5CA_namePos = 0;
        }

        D_8013C5F0_buttonPressTimers[4] = 4;
    } else if (m & 0x8) {
        Sound_PlaySE_800878D0(0xB);
        D_8013C5F0_buttonPressTimers[3] = 4;

        switch (D_8013C5CC_charPage) {
        case 0:
            D_8013C5CC_charPage = 1;
            D_8013C5CE_pageBase = 0x5A;
            D_8013C5D0_pageSize = 0x5A;
            D_8013C5D2_pageColumns = 0xF;
            D_8013C560_nameLabelShown[2] = -1;
            D_8013C560_nameLabelShown[3] = 1;
            D_8013C5C8_gridCursor = 0;
            break;
        case 1:
            D_8013C5CC_charPage = 2;
            D_8013C5CE_pageBase = 0xB4;
            D_8013C5D0_pageSize = 0x2C;
            D_8013C5D2_pageColumns = 0xB;
            D_8013C560_nameLabelShown[3] = -1;
            D_8013C560_nameLabelShown[4] = 1;
            D_8013C5C8_gridCursor = 0;
            break;
        case 2:
            D_8013C5CC_charPage = 0;
            D_8013C5CE_pageBase = 0;
            D_8013C5D0_pageSize = 0x5A;
            D_8013C5D2_pageColumns = 0xF;
            D_8013C560_nameLabelShown[4] = -1;
            D_8013C560_nameLabelShown[2] = 1;
            D_8013C5C8_gridCursor = 0;
            break;
        case 3:
            D_8013C5CC_charPage = 4;
            D_8013C5CE_pageBase = 0;
            D_8013C560_nameLabelShown[2] = 1;
            D_8013C560_nameLabelShown[3] = -1;
            break;
        case 4:
            D_8013C5CC_charPage = 3;
            D_8013C5CE_pageBase = 0x2C;
            D_8013C560_nameLabelShown[2] = -1;
            D_8013C560_nameLabelShown[3] = 1;
            break;
        }
    } else if (m & 0x4) {
        Sound_PlaySE_800878D0(0xB);
        D_8013C5F0_buttonPressTimers[2] = 4;

        switch (D_8013C5CC_charPage) {
        case 2:
            D_8013C5CC_charPage = 1;
            D_8013C5CE_pageBase = 0x5A;
            D_8013C5D0_pageSize = 0x5A;
            D_8013C5D2_pageColumns = 0xF;
            D_8013C560_nameLabelShown[4] = -1;
            D_8013C560_nameLabelShown[3] = 1;
            D_8013C5C8_gridCursor = 0;
            break;
        case 0:
            D_8013C5CC_charPage = 2;
            D_8013C5CE_pageBase = 0xB4;
            D_8013C5D0_pageSize = 0x2C;
            D_8013C5D2_pageColumns = 0xB;
            D_8013C560_nameLabelShown[2] = -1;
            D_8013C560_nameLabelShown[4] = 1;
            D_8013C5C8_gridCursor = 0;
            break;
        case 1:
            D_8013C5CC_charPage = 0;
            D_8013C5CE_pageBase = 0;
            D_8013C5D0_pageSize = 0x5A;
            D_8013C5D2_pageColumns = 0xF;
            D_8013C560_nameLabelShown[3] = -1;
            D_8013C560_nameLabelShown[2] = 1;
            D_8013C5C8_gridCursor = 0;
            break;
        case 3:
            D_8013C5CC_charPage = 4;
            D_8013C5CE_pageBase = 0;
            D_8013C560_nameLabelShown[2] = 1;
            D_8013C560_nameLabelShown[3] = -1;
            break;
        case 4:
            D_8013C5CC_charPage = 3;
            D_8013C5CE_pageBase = 0x2C;
            D_8013C560_nameLabelShown[2] = -1;
            D_8013C560_nameLabelShown[3] = 1;
            break;
        }
    }

    if (D_800E5548_padRepeat == 0x1000) {
        Sound_PlaySE_800878D0(0);

        if ((D_8013C5C8_gridCursor -= D_8013C5D2_pageColumns) < 0) {
            D_8013C5C8_gridCursor += D_8013C5D0_pageSize;
        }
    }

    if (D_800E5548_padRepeat == 0x4000) {
        Sound_PlaySE_800878D0(0);

        if ((D_8013C5C8_gridCursor += D_8013C5D2_pageColumns) >= D_8013C5D0_pageSize) {
            D_8013C5C8_gridCursor -= D_8013C5D0_pageSize;
        }
    }

    if (D_800E5548_padRepeat == 0x2000) {
        Sound_PlaySE_800878D0(0);

        if (++D_8013C5C8_gridCursor >= D_8013C5D0_pageSize) {
            D_8013C5C8_gridCursor = 0;
        }
    }

    if (D_800E5548_padRepeat == 0x8000) {
        Sound_PlaySE_800878D0(0);

        if (--D_8013C5C8_gridCursor < 0) {
            D_8013C5C8_gridCursor = D_8013C5D0_pageSize - 1;
        }
    }

    return 0;
}
