#include "ctx.h"

typedef struct SaveSlot {
    s32 unk0[6];
    u8 name[0x10];
    s32 unk28[0x1DE];
} SaveSlot;

extern u8 D_800A6CB0[];
extern u8 D_800E3946_cardSlot;
extern SaveSlot *Save_GetBlock_8009636C(void);

s32 Card_StoreSave_8001078C(SaveSlot *arg0) {
    u8 buf[0x10];
    s32 i;

    if (arg0->name[0] == 0) {
        D_800A6CB0[4] = D_800E3946_cardSlot + 0x6B;
        for (i = 0; i < 0x10; i++) {
            buf[i] = D_800A6CB0[i];
        }
    } else {
        for (i = 0; i < 0x10; i++) {
            buf[i] = arg0->name[i];
        }
    }
    *arg0 = *Save_GetBlock_8009636C();
    for (i = 0; i < 0x10; i++) {
        arg0->name[i] = buf[i];
    }
    return 0;
}
