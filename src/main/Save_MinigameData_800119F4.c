#include "ctx.h"

typedef struct SaveSlot {
    s32 unk0[6];
    u8 name[0x10];
    s32 unk28[0x1DE];
} SaveSlot;

extern SaveSlot *Save_GetBlock_8009636C(void);

u16 *Save_MinigameData_800119F4(s32 arg0) {
    SaveSlot *slot;

    slot = Save_GetBlock_8009636C();
    return (u16 *)((u8 *)slot + (arg0 * 0x84 + 0x168));
}
