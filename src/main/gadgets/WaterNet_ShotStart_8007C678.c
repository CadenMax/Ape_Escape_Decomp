#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[0x1F4];
    s32 pose15TransX;                   // translation of D_800F47F0_poseMats[15]
    s32 pose15TransY;                   // translation of D_800F47F0_poseMats[15]
    s32 pose15TransZ;                   // translation of D_800F47F0_poseMats[15]
    u8 pad200[0x14];
    s32 pose16TransX;                   // translation of D_800F47F0_poseMats[16]
    s32 pose16TransY;                   // translation of D_800F47F0_poseMats[16]
    s32 pose16TransZ;                   // translation of D_800F47F0_poseMats[16]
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
    D_800F5290_swim.x = (D_800F47F0_poseMats.pose15TransX + D_800F47F0_poseMats.pose16TransX) >> shift;
    D_800F5290_swim.y = (D_800F47F0_poseMats.pose15TransY + D_800F47F0_poseMats.pose16TransY) >> shift;
    D_800F5290_swim.z = (D_800F47F0_poseMats.pose15TransZ + D_800F47F0_poseMats.pose16TransZ) >> shift;
    Pad_Vibrate_8001418C(shift, 0xFF, 6, &D_800F5290_swim);
    Sound_PlaySE_800878D0(0x28);
}
