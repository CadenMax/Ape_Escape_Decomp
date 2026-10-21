#include "ctx.h"
#include "camera.h"

extern EventCam D_800B8D80_eventCam;
extern CameraCtl D_800E6990_cameraCtl;
extern void EventCam_EndSequence_8004D714(void);

void EventCam_StartSequence_8004D75C(void) {
    if (D_800E6990_cameraCtl.seqCamCount == 0) {
        EventCam_EndSequence_8004D714();
        return;
    }

    D_800B8D80_eventCam.seqIndex = 0;
    D_800B8D80_eventCam.id = 0;
    D_800B8D80_eventCam.framesLeft = 0;
    D_800B8D80_eventCam.inSequence = 1;
    D_800B8D80_eventCam.seqLeft = D_800E6990_cameraCtl.seqCamCount + 1;
}
