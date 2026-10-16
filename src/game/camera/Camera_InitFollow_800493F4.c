#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[0xA];
    s16 eyeX;                           // CameraActor.eye.vx
    s16 eyeY;                           // CameraActor.eye.vy
    s16 eyeZ;                           // CameraActor.eye.vz
    s16 unk10;
    s16 atX;                            // CameraActor.at.vx
    s16 atY;                            // CameraActor.at.vy
    s16 atZ;                            // CameraActor.at.vz
    s16 unk18;
    s16 lastFocusX;                     // CameraActor.lastFocusX
    s16 lastPosY;                       // CameraActor.lastPosY
    s16 lastFocusZ;                     // CameraActor.lastFocusZ
    u8 pad20[0x30 - 0x20];
    s8 stillFrames;                     // CameraActor.stillFrames
    s8 moveFrames;                      // CameraActor.moveFrames
    s8 recenterTimer;                   // CameraActor.recenterTimer
    s8 snap;                            // CameraActor.snap (1 here)
    s8 swingTimer;                      // CameraActor.swingTimer
    s8 blockHold;                       // CameraActor.blockHold
    s8 blockFrames;                     // CameraActor.blockFrames
    s8 clearFrames;                     // CameraActor.clearFrames
    s32 dist;                           // CameraActor.dist (0x460)
    s32 unk3C;
    s32 yaw;                            // CameraActor.yaw
    s32 prevYaw;                        // CameraActor.prevYaw
    u8 pad48[0x50 - 0x48];
    s16 unk50;
    s16 eyeNudgeY;                      // CameraActor.eyeNudgeY
    s16 unk54;
    s16 unk56;
    s16 unk58;
    s16 atNudgeY;                       // CameraActor.atNudgeY
    s16 unk5C;
    s16 unk5E;
    u8 pad60[0x6E - 0x60];
    s16 inputYaw;                         // CameraActor.inputYaw
    u8 pad70[0x80 - 0x70];
    s8 rcSwing;                         // CameraActor.rcSwing
    s8 rcAim;                           // CameraActor.rcAim (1 here)
} Struct800493F4;

extern Player D_800EC2A0_player;
extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);

void Camera_InitFollow_800493F4(Struct800493F4 *cam) {
    cam->yaw = Math_AngleXZ_80046360(-D_800EC2A0_player.dir.vx, -D_800EC2A0_player.dir.vz);
    cam->dist = 0x460;
    cam->inputYaw = 0;
    cam->stillFrames = 0;
    cam->moveFrames = 0;
    cam->recenterTimer = 0;
    cam->swingTimer = 0;
    cam->clearFrames = 0;
    cam->blockFrames = 0;
    cam->blockHold = 0;
    cam->rcSwing = 0;
    cam->rcAim = 1;
    cam->prevYaw = cam->yaw;
    cam->lastFocusX = D_800EC2A0_player.posX;
    cam->lastPosY = D_800EC2A0_player.posY;
    cam->lastFocusZ = D_800EC2A0_player.posZ;
    cam->unk50 = 0;
    cam->eyeNudgeY = 0;
    cam->unk54 = 0;
    cam->unk58 = 0;
    cam->atNudgeY = 0;
    cam->unk5C = 0;
    cam->eyeX = D_800EC2A0_player.posX - (D_800EC2A0_player.dir.vx >> 1);
    cam->eyeY = D_800EC2A0_player.posY - 0x172;
    cam->eyeZ = D_800EC2A0_player.posZ - (D_800EC2A0_player.dir.vz >> 1);
    cam->atX = D_800EC2A0_player.posX + (D_800EC2A0_player.dir.vx >> 2);
    cam->atY = D_800EC2A0_player.posY - 0x6E;
    cam->atZ = D_800EC2A0_player.posZ + (D_800EC2A0_player.dir.vz >> 2);
    cam->snap = 1;
}
