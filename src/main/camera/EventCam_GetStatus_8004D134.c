#include "ctx.h"
#include "camera.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} StructOut;

extern EventCam D_800B8D80_eventCam;

void EventCam_GetStatus_8004D134(StructOut *out) {
    out->unk0 = (s32) D_800B8D80_eventCam.framesLeft;
    out->unk4 = (s32) D_800B8D80_eventCam.id;
}
