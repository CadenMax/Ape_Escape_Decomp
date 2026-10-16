#include "ctx.h"
#include "player.h"
#include "gadget.h"

extern Gadgets D_800F51E0_gadgets;
extern s32 D_800F51E8;
extern Player D_800EC2A0_player;
extern s8 D_800EC392_heldGadget;
extern u8 D_800E69C2_camLookMode;
extern u8 D_800E69D6_camSlingshotAim;
extern void Gadget_StopSounds_8007A1E0(s32);
extern void StunClub_ResetState_8007AAC4(void);
extern void Trail_Clear_8001F8A4(void);
extern void Sound_PlaySE_800878D0(s32);
extern void Slingshot_ClearLockOns_8007A364(void);
extern void Camera_StartSlingshotAim_8004B4D8(void);
extern void RCCar_Spawn_80099440(s32, s32, s32);
extern void Camera_AimAtRCCar_8004AA44(void);
extern void Camera_EndSlingshotAim_8004B530(void);
extern void DashHoop_ClearRingGlow_8006DB28(void);
extern void Radar_ResetGadget_80099E00(void);
extern void Player_SetState_80064268(s32);
extern void Player_SwapStateForGadget_80067A7C(void);
extern s32 Pause_GetState_8007F634(void);
extern void Player_GadgetSwitchGlow_8006CE40(void);
extern void RCCar_ResetSignal_8006D004(void);

// Switches from gadget `b` to gadget `a`: releases what `b` had running
// (Gadget_StopSounds) and sets up `a`; returns 1 when the gadget changed.
// With a == b it acts on the held gadget instead: the Slingshot cycles its
// ammo row, the RC Car is spawned (unless stateFlags & 0xF0 is 0xC0).
// Callers: Gadget_SwitchOnPress, Pause_Run (the gadget screen),
// Gadget_SetupOnRoomEnter, Player_SetMode, Player_Update, Save_Load and
// Slingshot_UpdateGadget.
s32 Gadget_Switch_8007ACC4(s32 a, s32 b) {
    switch (b) {
    case 6:
        if (a != b) Gadget_StopSounds_8007A1E0(6);
        break;
    case 0:
        if (a != 0) Gadget_StopSounds_8007A1E0(0);
        break;
    case 2:
        if (a != b) Gadget_StopSounds_8007A1E0(2);
        break;
    case 4:
        Gadget_StopSounds_8007A1E0(4);
        break;
    }
    switch (a) {
    case 0:
        if (b != 0) {
            StunClub_ResetState_8007AAC4();
            Trail_Clear_8001F8A4();
        }
        break;
    case 6:
        if (b != 6) {
            D_800F51E8 = 0;
        }
        break;
    case 3:
        if (D_800EC392_heldGadget == a) {
            D_800F51E0_gadgets.ammoCycleTimer = 28;
            D_800F51E0_gadgets.slingAmmoType = (D_800F51E0_gadgets.slingAmmoType + 1) % 3;
            Sound_PlaySE_800878D0(3);
            Slingshot_ClearLockOns_8007A364();
        } else {
            D_800F51E0_gadgets.ammoPanelIn = 1;
            D_800F51E0_gadgets.ammoPanelX = 400;
            D_800F51E0_gadgets.slingAmmoType = 0;
            D_800F51E0_gadgets.u.slingshot.pouchSet = 0;
        }
        if (D_800E69C2_camLookMode == 1) {
            Camera_StartSlingshotAim_8004B4D8();
        }
        break;
    case 7:
        if ((D_800EC2A0_player.stateFlags & 0xF0) != 0xC0 && b == a) {
            RCCar_Spawn_80099440(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
            Camera_AimAtRCCar_8004AA44();
            Sound_PlaySE_800878D0(0x2E);
        }
        if (D_800E69D6_camSlingshotAim == 1) {
            Camera_EndSlingshotAim_8004B530();
        }
        break;
    case 4:
        D_800F51E0_gadgets.u.dashHoop.dashing = 0;
        D_800F51E0_gadgets.u.dashHoop.charge = 0;
        D_800F51E0_gadgets.u.dashHoop.hoops[0] = 0;
        D_800F51E0_gadgets.u.dashHoop.hoops[1] = 0;
        D_800F51E0_gadgets.u.dashHoop.hoops[2] = 0;
        D_800F51E0_gadgets.u.dashHoop.voiceSpin = -1;
        D_800F51E0_gadgets.u.dashHoop.voiceDash = -1;
        DashHoop_ClearRingGlow_8006DB28();
        break;
    case 2:
        if (b != 2) {
            Radar_ResetGadget_80099E00();
        }
        break;
    case 5:
        D_800F51E0_gadgets.u.magicPunch.reachTarget = 0x400;
        D_800F51E0_gadgets.u.magicPunch.state = 0;
        D_800F51E0_gadgets.u.magicPunch.fistShape = 0;
        D_800F51E0_gadgets.u.magicPunch.armShape = 0;
        D_800F51E0_gadgets.u.magicPunch.reach = 0x400;
        break;
    case 1:
        break;
    }
    D_800EC2A0_player.heldGadget = a;
    D_800EC2A0_player.prevGadget = b;
    if (a != 3 && D_800E69D6_camSlingshotAim == 1) {
        Camera_EndSlingshotAim_8004B530();
    }
    if (b != a) {
        if (b != -1 && a != 9) {
            Sound_PlaySE_800878D0(0x24);
        }
        if (D_800EC2A0_player.state >= 0x80) {
            Player_SetState_80064268(D_800EC2A0_player.groundY > D_800EC2A0_player.posY ? 0x24 : 0);
        }
        Player_SwapStateForGadget_80067A7C();
        if (Pause_GetState_8007F634() == 0) {
            Player_GadgetSwitchGlow_8006CE40();
        }
        if (a == 7) {
            RCCar_ResetSignal_8006D004();
        }
        return 1;
    }
    return 0;
}
