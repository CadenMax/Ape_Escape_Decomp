#include "ctx.h"

typedef struct Struct8007D240 {
    s32 unk0; // 0x00
    s32 unk4; // 0x04
    s32 value;                          // pointer to the edited value
    void (*cb)(void);                   // change callback
    s32 min;                            // lowest value
    s32 max;                            // highest value
    s32 initValue;                      // value read at bind time; R2 restores it
    s32 step;                           // d-pad step
    s8 type;                            // value type 0 s8, 1 s16, 2 s32, 3 u8
} Struct8007D240;

extern void DebugMenu_NoCallback_8007D170(void);
extern s32 DebugMenu_ReadValue_8007D178(s32 arg0, s32 arg1);

void DebugMenu_BindValue_8007D240(Struct8007D240 *item, s32 addr, s32 type) {
    item->type = type;
    item->cb = &DebugMenu_NoCallback_8007D170;
    item->value = addr;
    item->initValue = DebugMenu_ReadValue_8007D178(addr, type);
    item->min = -0x270F;
    item->max = 0x270F;
    item->step = 1;
}
