#include "ctx.h"

typedef struct {
    char pad[0x20];
    short unk20;
    char pad2[2];
    char unk24;
} Struct_800B8D80;

extern Struct_800B8D80 D_800B8D80_eventCam;

void EventCam_Clear_8004D110(void) {
    D_800B8D80_eventCam.unk20 = 0;
    D_800B8D80_eventCam.unk24 = 0;
}
