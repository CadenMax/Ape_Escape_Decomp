#include "ctx.h"

typedef struct GameState {
    char pad0[0x812E];
    u16 unk812E;
    char pad130[0x28];
    u16 unk8158;
} GameState;

extern GameState D_800EC410;
extern s8 D_800EC392_heldGadget;
extern s32 D_800F5B50;

extern s32 func_8005AB20(void);

// True when the camera should follow the RC Car: gadget 7 held, D_800F5B50 set,
// no special camera (+0x8158 == 0) and not in rooms 0x35, 0x36, 0x3A, 0x50, 0x52,
// 0x54 or 0x61.
s32 RCCar_CameraFollows_8004A998(void) {
    if (func_8005AB20() != 0) {
        return 0;
    }
    return (D_800EC392_heldGadget == 7) && (D_800F5B50 != 0) && (D_800EC410.unk8158 == 0) &&
           (D_800EC410.unk812E != 0x3A) && (D_800EC410.unk812E != 0x35) &&
           (D_800EC410.unk812E != 0x36) && (D_800EC410.unk812E != 0x50) &&
           (D_800EC410.unk812E != 0x52) && (D_800EC410.unk812E != 0x54) &&
           (D_800EC410.unk812E != 0x61);
}
