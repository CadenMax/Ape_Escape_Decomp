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
    s32 unk3C8;
} ScratchPad7F644;

extern Struct800BF034 D_800BF034_pause;
extern s16 D_800BF036;
extern Game D_800EC410_game;
extern s32 D_800EC414_gamePrim;
extern u8 D_800F4D60[];

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern s32 Pause_ButtonEnabled_800820C4(s32);
extern void Model_DrawScreen_800207D4(void *, void *, void *, void *);

// Draws face-button i of the pause ring at (x, y); called four times per
// frame by Pause_Run.
s32 Pause_DrawRingButton_8007F644(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    ScratchPad7F644 *scr = (ScratchPad7F644 *)0x1F800000;
    Vec3s16 sp10;
    Vec3s16 sp18;
    s32 sp20[3];
    s32 temp;
    s32 temp2;
    s32 temp3;

    if (arg3 >= 0) {
        sp18.x = func_8002FC40(D_800EC410_game.frame << 6) >> 4;
        sp18.y = func_8002FB70(D_800EC410_game.frame << 6) >> 4;
        sp18.z = 0;
    } else {
        sp18.x = 0;
        sp18.y = 0;
        sp18.z = 0;
    }

    switch (D_800BF034_pause.state) {
    case 1:
        temp = 0x1000 - (D_800BF034_pause.timer << 8);
        sp20[0] = temp;
        sp20[1] = temp;
        sp20[2] = temp;
        /* fallthrough */
    case 3:
        if (arg3 == -1) {
            temp2 = D_800BF036 * 0x600;
        } else {
            temp2 = 0x1000 - (D_800BF036 << 8);
        }
        sp20[0] = temp2;
        sp20[1] = temp2;
        sp20[2] = temp2;
        break;
    case 2:
        temp3 = 0x1000 - (D_800BF034_pause.timer << 6);
        if (temp3 < 0x800) {
            temp3 = 0x800;
        }
        sp20[0] = temp3;
        sp20[1] = temp3;
        sp20[2] = temp3;
        arg0 = (arg0 * temp3) >> 12;
        arg1 = (arg1 * temp3) >> 12;
        break;
    }

    sp10.x = arg0 + 0xC0;
    sp10.y = arg1 + 0x80;
    sp10.z = 0x148;
    D_800EC414_gamePrim = arg4;

    switch (arg2) {
    case 0:
        arg2 = 2;
        break;
    case 1:
        arg2 = 3;
        break;
    case 2:
        arg2 = 1;
        break;
    default:
        arg2 = 0;
        break;
    }

    if (Pause_ButtonEnabled_800820C4(arg2) != 0) {
        scr->unk3C8 = 0;
    } else {
        scr->unk3C8 = 1;
        sp18.x = 0;
        sp18.y = 0;
        sp18.z = 0;
    }
    Model_DrawScreen_800207D4(&D_800F4D60[arg2 * 16], &sp10, &sp18, sp20);
    return D_800EC414_gamePrim;
}
