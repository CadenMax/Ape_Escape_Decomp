#include "ctx.h"

extern void Card_Request_80010000(s32, s32);
extern void MemCard_OnCheck_801383F8(void);
extern void MemCard_OnNoCard_8013875C(void);
extern void MemCard_OnSaveCheck_8013853C(void);
extern void MemCard_OnSaveWrite_80138604(void);
extern void MemCard_OnRenameWrite_8013B420(void);
extern void MemCard_OnFormat_80138814(void);
extern void MemCard_OnDelete_801386E4(void);
extern void MemCard_OnPollCard_801384D4(void);
extern s16 D_8013AF7E_state;

// Thread body: never returns; MemCard_ThreadRun switches into it once per frame.
void MemCard_CardThread_801382B4(void) {
    for (;;) {
again:
        switch (D_8013AF7E_state) {
        case 0:
            MemCard_OnCheck_801383F8();
            Card_Request_80010000(4, 0);
            break;
        case 2:
            MemCard_OnNoCard_8013875C();
            Card_Request_80010000(4, 0);
            break;
        case 6:
            MemCard_OnSaveCheck_8013853C();
            break;
        case 8:
            MemCard_OnSaveWrite_80138604();
            break;
        case 17:
            MemCard_OnRenameWrite_8013B420();
            break;
        case 10:
            MemCard_OnFormat_80138814();
            break;
        case 12:
            MemCard_OnDelete_801386E4();
            break;
        case 1: case 4: case 5: case 7: case 9: case 11: case 13: case 15: case 16:
            MemCard_OnPollCard_801384D4();
            Card_Request_80010000(4, 0);
            break;
        case 3:
        case 14:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40:
        case 41:
        case 42:
        case 43:
        case 44:
        case 45:
            break;
        default:
            goto again;
        }
    }
}
