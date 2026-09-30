#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern s8 D_800EC392_heldGadget;
extern s32 D_800F5B50_rcCarActive;

extern s32 StageActor_RoomId_8005AB20(void);

// True when the camera should follow the RC Car: gadget 7 held, D_800F5B50_rcCarActive set,
// no special camera (+0x8158 == 0) and not in rooms 0x35, 0x36, 0x3A, 0x50, 0x52,
// 0x54 or 0x61.
s32 RCCar_CameraFollows_8004A998(void) {
    if (StageActor_RoomId_8005AB20() != 0) {
        return 0;
    }
    return (D_800EC392_heldGadget == 7) && (D_800F5B50_rcCarActive != 0) && (D_800EC410_game.playerMode == 0) &&
           (D_800EC410_game.room != 0x3A) && (D_800EC410_game.room != 0x35) &&
           (D_800EC410_game.room != 0x36) && (D_800EC410_game.room != 0x50) &&
           (D_800EC410_game.room != 0x52) && (D_800EC410_game.room != 0x54) &&
           (D_800EC410_game.room != 0x61);
}
