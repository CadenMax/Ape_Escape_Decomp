#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct800E3940;

extern s16 D_8013AF7E_state;
extern Struct800E3940 D_800E3940_card;
extern void MemCard_PocketOnDownloadCheck_8013D854(void);
extern void MemCard_PocketOnPollCard_8013DA20(void);
extern void MemCard_PocketOnDownloadConfirm_8013DC98(void);
extern void MemCard_PocketOnDownloadNoCard_8013DA9C(void);
extern void MemCard_PocketOnDownloading_8013DC10(void);
extern void MemCard_PocketOnFormat_8013DF60(void);
extern void Card_Request_80010000(s32, s32);

void MemCard_PocketDownloadThread_8013D6A8(void) {
    while (1) {
        switch (D_8013AF7E_state) {
        case 19:
            MemCard_PocketOnDownloadCheck_8013D854();
            if (D_800E3940_card.unk4 != 13) {
                Card_Request_80010000(11, 0);
            }
            break;
        case 14:
        case 20:
        case 23:
        case 24:
        case 36:
            MemCard_PocketOnPollCard_8013DA20();
            Card_Request_80010000(11, 0);
            break;
        case 26:
        case 37:
        case 39:
        case 48:
            MemCard_PocketOnDownloadConfirm_8013DC98();
            Card_Request_80010000(11, 0);
            break;
        case 18:
            MemCard_PocketOnDownloadNoCard_8013DA9C();
            if (D_800E3940_card.unk4 != 13) {
                Card_Request_80010000(11, 0);
            }
            break;
        case 21:
            MemCard_PocketOnDownloading_8013DC10();
            break;
        case 25:
            MemCard_PocketOnFormat_8013DF60();
            break;
        }
    }
}
