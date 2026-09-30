#include "ctx.h"

typedef struct Struct800F51E0 {
    u8 pad0[0xA3];
    u8 unkA3;
} Struct800F51E0;

extern Struct800F51E0 D_800F51E0_gadgets;
extern void func_8006CE40(void);

// Calls func_8006CE40 and stores arg0 in gadgets+0xA3 when it changes; MagicPunch_Update passes 0 in climbing/ledge/segment states, else 1; also DashHoop_Update_800987C0, Radar_DrawGadget_8009A5C8.
void func_8007CD6C(s32 arg0) {
    if (D_800F51E0_gadgets.unkA3 != arg0) {
        func_8006CE40();
        D_800F51E0_gadgets.unkA3 = arg0;
    }
}
