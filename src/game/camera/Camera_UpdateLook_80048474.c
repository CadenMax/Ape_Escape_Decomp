#include "ctx.h"
#include "player.h"
#include "game.h"
#include "pad.h"
#include "camera.h"

extern u8 D_800E69C2_camLookMode;
extern u8 D_800E69D6_camSlingshotAim;
extern Pad D_800E53E0_pad;
extern CameraCtl D_800E6990_cameraCtl;
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern CameraActor *D_800B4E00_cameras;

extern void Sound_PlaySE_800878D0(s32);
extern void Camera_EndRadarView_80048768(void);
extern void Camera_ExitLook_80048450(void);
extern void Camera_EndSlingshotAim_8004B530(void);
extern s32 Game_PlayerInControl_8005DCA8(void);
extern void Camera_DenyViewChange_800489AC(void);
extern s32 EventCam_IsPlaying_8004D124(void);
extern void Camera_StartSlingshotAim_8004B4D8(void);
extern void Camera_EnterLook_800483B8(void);
extern void Camera_StartRecenter_80047674(CameraActor *);
extern void Camera_FirstPerson_8004ACA4(CameraActor *);

void Camera_UpdateLook_80048474(CameraActor *cam) {
    CameraActor *follow;
    s32 mode;
    s32 pstate;

    if (D_800E69C2_camLookMode == 1) {
        if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 5) {
            Camera_ExitLook_80048450();
            cam->dist = cam->baseDist;
            Camera_EndRadarView_80048768();
            Sound_PlaySE_800878D0(5);
        }
    } else if (EventCam_IsPlaying_8004D124() == 0) {
        if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 1) {
            if (D_800EC410_game.room == 0x13 || D_800EC410_game.room == 0x24) {
                Camera_DenyViewChange_800489AC();
            } else {
                mode = D_800EC410_game.playerMode;
                if (mode != 1) {
                    if (mode != 0 && mode < 4) {
                        Camera_DenyViewChange_800489AC();
                    } else if (D_800EC2A0_player.heldGadget != 2) {
                        if (D_800EC2A0_player.heldGadget == 3) {
                            if (D_800E69D6_camSlingshotAim == 1) {
                                Camera_EndSlingshotAim_8004B530();
                            } else {
                                pstate = D_800EC2A0_player.state;
                                switch (pstate) {
                                case 0:
                                case 3:
                                case 5:
                                case 8:
                                case 9:
                                case 10:
                                case 16:
                                case 17:
                                case 19:
                                case 128:
                                case 129:
                                case 130:
                                case 131:
                                case 132:
                                case 133:
                                case 134:
                                case 135:
                                    Camera_StartSlingshotAim_8004B4D8();
                                    break;
                                }
                            }
                        } else {
                            pstate = D_800EC2A0_player.state;
                            if (pstate < 0 || (pstate >= 2 && pstate != 0x46)) {
                                Camera_DenyViewChange_800489AC();
                            } else {
                                Camera_EnterLook_800483B8();
                            }
                        }
                    }
                }
            }
        }

        if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 4) {
            if (D_800E6990_cameraCtl.slingshotAim == 1) {
                Camera_EndSlingshotAim_8004B530();
            } else if (D_800E6990_cameraCtl.lookMode != 1 && D_800E6990_cameraCtl.locked == 0 &&
                       D_800E6990_cameraCtl.forced == 0 && D_800EC410_game.playerMode != 1 &&
                       Game_PlayerInControl_8005DCA8() != 0) {
                follow = &D_800B4E00_cameras[D_800E6990_cameraCtl.followCam];
                if (follow->recenterTimer < 0xF) {
                    Camera_StartRecenter_80047674(follow);
                    follow->rcAim = 0;
                    Sound_PlaySE_800878D0(4);
                }
            }
        }
    }

    Camera_FirstPerson_8004ACA4(cam);
}
