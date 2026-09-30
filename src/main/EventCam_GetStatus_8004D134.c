#include "ctx.h"

typedef struct {
    char pad0[0x20];
    s16 unk20;
    char pad22[4];
    s8 unk26;
} StructB8D80;

typedef struct {
    s32 unk0;
    s32 unk4;
} StructOut;

extern StructB8D80 D_800B8D80_eventCam;

void EventCam_GetStatus_8004D134(StructOut *arg0) {
    arg0->unk0 = (s32) D_800B8D80_eventCam.unk20;
    arg0->unk4 = (s32) D_800B8D80_eventCam.unk26;
}
