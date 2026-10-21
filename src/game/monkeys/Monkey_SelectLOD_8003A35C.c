#include "ctx.h"
#include "monkey.h"
#include "game.h"

extern Monkey *D_800B4DC8_curMonkey;
extern Game D_800EC410_game;
extern u8 D_800E69C8_camRadarView;
extern u8 D_800F4670_cameraEye[];

extern void Model_Bind_80015AE0(void *, s32);
extern s32 Vec_DistanceXZ_800345F4(void *, void *);

// Level of detail for D_800B4DC8_curMonkey: XZ distance to the camera position
// D_800F4670_cameraEye < 1000 -> 0, < 2000 -> 1, else 2 (0 whenever D_800E69C8_camRadarView == 1);
// actions (+0x78) 0x1E / 0x20 force 3. A change swaps in model
// D_800EC410_game+0x81AC[lod] and records it at +0xD5. Called by Monkey_Init and every third
// frame per monkey, staggered by its nearSlot (Monkeys_UpdateNear).
void Monkey_SelectLOD_8003A35C(void) {
    s32 temp;
    u8 old;
    s32 mode;
    u8 state;

    state = D_800B4DC8_curMonkey->action;
    old = D_800B4DC8_curMonkey->lod;

    if ((state == 0x1E) || (state == 0x20)) {
        mode = 3;
        D_800B4DC8_curMonkey->height = 0x100;
    } else {
        temp = Vec_DistanceXZ_800345F4(&D_800B4DC8_curMonkey->posX, D_800F4670_cameraEye);
        if ((D_800E69C8_camRadarView == 1) || (temp < 0x3E8)) {
            mode = 0;
        } else if (temp < 0x7D0) {
            mode = 1;
        } else {
            mode = 2;
        }
    }

    if (old != mode) {
        Model_Bind_80015AE0(D_800B4DC8_curMonkey, D_800EC410_game.monkeyLods[mode]);
        D_800B4DC8_curMonkey->lod = mode;
    }
}
