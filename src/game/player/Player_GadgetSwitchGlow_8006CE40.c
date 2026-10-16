#include "ctx.h"
#include "player.h"
#include "camera.h"

typedef struct Struct800B4E48 {
    u16 vx;                             // 0x00 body point x
    u16 vy;                             // 0x02 body point y
    u16 vz;                             // 0x04 body point z
} Struct800B4E48;

extern CameraCtl D_800E6990_cameraCtl;
extern Struct800B4E48 D_800B4E48_playerBodyPoint;
extern Player D_800EC2A0_player;

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// Effect 0x115 at Spike's body point D_800B4E48_playerBodyPoint pushed ahead by facing and motion, skipped in look / slingshot views. Gadget_Switch after a switch, and Gadget_SetShown_8007CD6C when the gadget's shown flag changes.
// Was Player_GadgetPuff. In game (in-game check, 2026-10-08-ingame-tests-round1/q2-verdicts.tsv) it draws a soft white-green
// glow around Spike's whole body on a gadget switch; stubbed, the glow is gone and nothing else changes.
void Player_GadgetSwitchGlow_8006CE40(void) {
    s16 pos[3];

    if (D_800E6990_cameraCtl.lookMode != 1 && D_800E6990_cameraCtl.slingshotAim != 1) {
        pos[0] = D_800B4E48_playerBodyPoint.vx + D_800EC2A0_player.dir.vx / 64 + D_800EC2A0_player.moveX * 4;
        pos[1] = D_800B4E48_playerBodyPoint.vy + D_800EC2A0_player.moveY * 4;
        pos[2] = D_800B4E48_playerBodyPoint.vz + D_800EC2A0_player.dir.vz / 64 + D_800EC2A0_player.moveZ * 4;
        Effect_Spawn_80069918(0x115, pos);
    }
}
