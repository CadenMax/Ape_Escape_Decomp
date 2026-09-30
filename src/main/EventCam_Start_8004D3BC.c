#include "ctx.h"
#include "camera.h"

typedef struct {
    u8 pad0[0x26];
    s8 unk26;
    u8 pad27[2];
    u8 unk29;
} Struct800B8D80;

extern CameraCtl D_800E6990_cameraCtl;
extern Struct800B8D80 D_800B8D80_eventCam;
extern u8 D_800A4E90_strIllegalEventCam[];

extern void func_800A3800(u8 *);
extern void EventCam_Load_8004D154(s32);
extern void StageClock_Stop_8005DD58(void);

// Starts event camera `id` from the room's table (32-byte entries at
// D_800E6990_cameraCtl+0x60, count +0x68); a bad id prints "Illegal EventCam ID.".
// Event cameras run camera scripts (CameraScript_Run), which can end a stage.
void EventCam_Start_8004D3BC(s32 id) {
    if (id >= (s32)D_800E6990_cameraCtl.eventCamCount) {
        func_800A3800(D_800A4E90_strIllegalEventCam);
        return;
    }
    D_800E6990_cameraCtl.slingshotAim = 0;
    EventCam_Load_8004D154((s32)(D_800E6990_cameraCtl.eventCams + (id * 32)));
    D_800B8D80_eventCam.unk29 = 0;
    D_800B8D80_eventCam.unk26 = id;
    StageClock_Stop_8005DD58();
}
