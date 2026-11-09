// camera_hook.c: the camera motion hook dispatch (calls entry `index` of D_800AF220_camMotionHooks),
// 0x8004D8A0-0x8004D8D8, Camera_CallMotionHook alone. One of the developers' original files, a
// one-function file, recovered from the link layout: nop padding closes the text on both sides (3 words
// after EventCam_UpdateSequence, 2 before Ground_FindFloor at 0x8004D8E0); its data (the hook table
// D_800AF220_camMotionHooks) is its own (build/tu-map/main.tsv).
#include "ctx.h"
#include "camera.h"

typedef void (*FuncPtr)(s32);

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
FuncPtr D_800AF220_camMotionHooks[] = {
    0, (FuncPtr)0x8013D000, (FuncPtr)0x8013D20C, (FuncPtr)Camera_ForceFollow_8004B5A0, (FuncPtr)0x8013D000,
    (FuncPtr)0x8013D000, (FuncPtr)0x8013D000, (FuncPtr)0x8013D5C4, 0, (FuncPtr)0x8013F37C, (FuncPtr)0x8013D000,
    (FuncPtr)0x80140B0C, (FuncPtr)0x8013D000, (FuncPtr)0x8013D0C8, 0, 0,
};

void Camera_CallMotionHook_8004D8A0(s32 cam, s32 index) {
    D_800AF220_camMotionHooks[index](cam);
}
