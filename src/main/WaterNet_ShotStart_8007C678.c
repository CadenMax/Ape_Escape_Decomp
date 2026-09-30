#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[0x1F4];
    s32 unk1F4;
    s32 unk1F8;
    s32 unk1FC;
    u8 pad200[0x14];
    s32 unk214;
    s32 unk218;
    s32 unk21C;
} Struct800F47F0;

extern SwimState D_800F5290_swim;
extern Player D_800EC2A0_player;
extern Struct800F47F0 D_800F47F0_poseMats;

extern void Sound_PlaySE_800878D0(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32, SwimState *);

// Starts the Water Net shot (Player_Draw: R3 newly pressed while swimming, with cookies, when no shot is
// running). The game's help text says R3 in the water will "launch the net" (PAL .bin 0x2AA2F9), and
// Capture_Draw_8007BD98 draws the water net at the shot position.
void WaterNet_ShotStart_8007C678(void) {
    s32 shift = 1;

    D_800F5290_swim.dir = D_800EC2A0_player.swimDir;
    D_800F5290_swim.shotTimer = shift;
    D_800F5290_swim.scale = 0x200;
    D_800F5290_swim.x = (D_800F47F0_poseMats.unk1F4 + D_800F47F0_poseMats.unk214) >> shift;
    D_800F5290_swim.y = (D_800F47F0_poseMats.unk1F8 + D_800F47F0_poseMats.unk218) >> shift;
    D_800F5290_swim.z = (D_800F47F0_poseMats.unk1FC + D_800F47F0_poseMats.unk21C) >> shift;
    Pad_Vibrate_8001418C(shift, 0xFF, 6, &D_800F5290_swim);
    Sound_PlaySE_800878D0(0x28);
}
