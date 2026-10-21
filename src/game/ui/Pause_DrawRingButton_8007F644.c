#include "ctx.h"
#include "game.h"

typedef struct {
    s8 state; // pause screen, see Pause_Run_8007FAB0
    s8 toGadgets; // open straight into gadget select
    s16 timer;
} Struct800BF034;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct {
    s32 pad[242];
    s32 drawMode;                       // Model_DrawScreen mode: 0 model colours, 1 colours / 4 (greyed out)
} ScratchPad7F644;

extern Struct800BF034 D_800BF034_pause;
extern s16 D_800BF036_pauseTimer;
extern Game D_800EC410_game;
extern s32 D_800EC414_gamePrim;
extern u8 D_800F4D60_itemModel7[];

extern s32 rcos(s32);
extern s32 rsin(s32);
extern s32 Pause_ButtonEnabled_800820C4(s32);
extern void Model_DrawScreen_800207D4(void *, void *, void *, void *);

// Draws face-button i of the pause ring (model D_800F4D60_itemModel7[n], greyed when
// Pause_ButtonEnabled is 0) at (x, y) from the screen centre; Pause_Run calls it
// four times per frame in ring states 1-3.
s32 Pause_DrawRingButton_8007F644(s32 x, s32 y, s32 button, s32 arg3, s32 prim) {
    ScratchPad7F644 *scr = (ScratchPad7F644 *)0x1F800000;
    Vec3s16 pos;
    Vec3s16 rot;
    s32 scale[3];
    s32 temp;
    s32 temp2;
    s32 temp3;

    if (arg3 >= 0) {
        rot.x = rcos(D_800EC410_game.frame << 6) >> 4;
        rot.y = rsin(D_800EC410_game.frame << 6) >> 4;
        rot.z = 0;
    } else {
        rot.x = 0;
        rot.y = 0;
        rot.z = 0;
    }

    switch (D_800BF034_pause.state) {
    case 1:
        temp = 0x1000 - (D_800BF034_pause.timer << 8);
        scale[0] = temp;
        scale[1] = temp;
        scale[2] = temp;
        // fallthrough
    case 3:
        if (arg3 == -1) {
            temp2 = D_800BF036_pauseTimer * 0x600;
        } else {
            temp2 = 0x1000 - (D_800BF036_pauseTimer << 8);
        }

        scale[0] = temp2;
        scale[1] = temp2;
        scale[2] = temp2;
        break;
    case 2:
        temp3 = 0x1000 - (D_800BF034_pause.timer << 6);
        if (temp3 < 0x800) {
            temp3 = 0x800;
        }

        scale[0] = temp3;
        scale[1] = temp3;
        scale[2] = temp3;
        x = (x * temp3) >> 12;
        y = (y * temp3) >> 12;
        break;
    }

    pos.x = x + 0xC0;
    pos.y = y + 0x80;
    pos.z = 0x148;
    D_800EC414_gamePrim = prim;

    switch (button) {
    case 0:
        button = 2;
        break;
    case 1:
        button = 3;
        break;
    case 2:
        button = 1;
        break;
    default:
        button = 0;
        break;
    }

    if (Pause_ButtonEnabled_800820C4(button) != 0) {
        scr->drawMode = 0;
    } else {
        scr->drawMode = 1;
        rot.x = 0;
        rot.y = 0;
        rot.z = 0;
    }

    Model_DrawScreen_800207D4(&D_800F4D60_itemModel7[button * 16], &pos, &rot, scale);
    return D_800EC414_gamePrim;
}
