#include "ctx.h"
#include "camera.h"

typedef struct {
    s32 framesLeft;                     // EventCam.framesLeft
    s32 id;                             // EventCam.id
} StructOut;

extern EventCam D_800B8D80_eventCam;

void EventCam_GetStatus_8004D134(StructOut *out) {
    out->framesLeft = (s32) D_800B8D80_eventCam.framesLeft;
    out->id = (s32) D_800B8D80_eventCam.id;
}
