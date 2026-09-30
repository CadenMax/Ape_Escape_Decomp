#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct800E3940;

extern s16 D_8013AF7E_state;
extern Struct800E3940 D_800E3940_card;
extern void MemCard_PocketOnTransferCheck_8013D94C(void);
extern void MemCard_PocketOnLoading_8013DE10(void);
extern void MemCard_PocketOnLoadDone_8013DED4(void);
extern void MemCard_PocketOnTransferNoCard_8013DB68(void);
extern void MemCard_PocketOnPollCard_8013DA20(void);
extern void Card_Request_80010000(s32, s32);

void MemCard_PocketTransferThread_8013D784(void) {
    while (1) {
        switch (D_8013AF7E_state) {
        case 19:
            MemCard_PocketOnTransferCheck_8013D94C();
            if (D_800E3940_card.unk4 != 13) {
                Card_Request_80010000(11, 0);
            }
            break;
        case 32:
            MemCard_PocketOnLoading_8013DE10();
            break;
        case 33:
            MemCard_PocketOnLoadDone_8013DED4();
            break;
        case 18:
            MemCard_PocketOnTransferNoCard_8013DB68();
            Card_Request_80010000(11, 0);
            break;
        case 29:
        case 30:
        case 31:
        case 34:
        case 36:
        case 40:
        case 49:
            MemCard_PocketOnPollCard_8013DA20();
            Card_Request_80010000(11, 0);
            break;
        }
    }
}
