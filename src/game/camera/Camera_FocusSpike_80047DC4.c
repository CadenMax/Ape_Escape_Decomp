#include "ctx.h"
#include "player.h"
#include "camera.h"

typedef struct {
    u8 pad0[0x18];
    s16 x;
    s16 y;
    s16 z;
    u8 pad1E[0x2C - 0x1E];
    s32 groundY;                        // ground height under the focus: Player.groundY (Camera_FocusSpike), or Ground_GetHeight at the radar target's focus (Camera_UpdateRadar)
    u8 pad30[0x68 - 0x30];
    s32 moveX;                          // focus displacement this frame (Player.moveX)
    s32 moveY;                          // focus displacement this frame (Player.moveY)
    s32 moveZ;                          // focus displacement this frame (Player.moveZ)
} Scratch;

extern Player D_800EC2A0_player;
extern CameraCtl D_800E6990_cameraCtl;

extern void Model_GetRootTrans_800154FC(Player *, SVECTOR *);

void Camera_FocusSpike_80047DC4(void) {
    Scratch *sp;

    Model_GetRootTrans_800154FC(&D_800EC2A0_player, (SVECTOR *)0x1F800010);
    *(SVECTOR *)0x1F800040 = D_800EC2A0_player.dir;
    sp = (Scratch *)0x1F800000;
    sp->x = D_800EC2A0_player.posX;
    sp->y = D_800EC2A0_player.posY;
    sp->z = D_800EC2A0_player.posZ;
    sp->moveX = D_800EC2A0_player.moveX;
    sp->moveY = D_800EC2A0_player.moveY;
    sp->moveZ = D_800EC2A0_player.moveZ;
    sp->groundY = D_800EC2A0_player.groundY;
    D_800E6990_cameraCtl.focus = *(SVECTOR *)0x1F800010;
    D_800E6990_cameraCtl.focusDir = *(SVECTOR *)0x1F800040;
}
