#include "ctx.h"
#include "camera.h"

typedef struct Unk800B8D80 {
    u8 unk0[0x20];
    s16 unk20;
    s16 unk22;
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
    s8 unk28;
    s8 unk29;
} Unk800B8D80;

extern Unk800B8D80 D_800B8D80_eventCam;
extern CameraCtl D_800E6990_cameraCtl;
extern void EventCam_EndSequence_8004D714(void);

void EventCam_StartSequence_8004D75C(void) {
    if (D_800E6990_cameraCtl.seqCamCount == 0) {
        EventCam_EndSequence_8004D714();
        return;
    }
    D_800B8D80_eventCam.unk25 = 0;
    D_800B8D80_eventCam.unk26 = 0;
    D_800B8D80_eventCam.unk20 = 0;
    D_800B8D80_eventCam.unk29 = 1;
    D_800B8D80_eventCam.unk24 = D_800E6990_cameraCtl.seqCamCount + 1;
}
