#include "ctx.h"
#include "camera.h"

extern EventCam D_800B8D80_eventCam;

void EventCam_Clear_8004D110(void) {
    D_800B8D80_eventCam.framesLeft = 0;
    D_800B8D80_eventCam.seqLeft = 0;
}
