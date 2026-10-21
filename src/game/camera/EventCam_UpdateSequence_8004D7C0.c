#include "ctx.h"
#include "camera.h"
#include "pad.h"

extern EventCam D_800B8D80_eventCam;
extern Pad D_800E53E0_pad;
extern u8 *D_800E69F4_camSeqCams;

extern void EventCam_EndSequence_8004D714(void);
extern void EventCam_Load_8004D154(s32);

void EventCam_UpdateSequence_8004D7C0(void) {
    if (D_800B8D80_eventCam.seqLeft != 0) {
        if (D_800B8D80_eventCam.framesLeft == 0) {
            if (--D_800B8D80_eventCam.seqLeft == 0) {
                EventCam_EndSequence_8004D714();
            } else {
                EventCam_Load_8004D154((s32) (D_800E69F4_camSeqCams + D_800B8D80_eventCam.seqIndex * 32));

                if (D_800B8D80_eventCam.next != 0) {
                    D_800B8D80_eventCam.fade = 0;
                    D_800B8D80_eventCam.next = 0;
                }

                D_800B8D80_eventCam.seqIndex++;
                D_800B8D80_eventCam.id = D_800B8D80_eventCam.seqIndex;
            }
        }

        if ((D_800E53E0_pad.held & D_800E53E0_pad.changed) & 0x8E0) {
            EventCam_EndSequence_8004D714();
        }
    }
}
