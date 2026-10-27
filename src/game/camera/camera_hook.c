// camera_hook.c: the camera motion hook dispatch (calls entry `index` of D_800AF220_camMotionHooks),
// 0x8004D8A0-0x8004D8D8, Camera_CallMotionHook alone. One of the developers' original files, a
// one-function file, recovered from the link layout: nop padding closes the text on both sides (3 words
// after EventCam_UpdateSequence, 2 before Ground_FindFloor at 0x8004D8E0); its data (the hook table
// D_800AF220_camMotionHooks) is its own (build/tu-map/main.tsv).
#include "ctx.h"
#include "camera.h"

typedef void (*FuncPtr)(s32);

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern FuncPtr D_800AF220_camMotionHooks[];

void Camera_CallMotionHook_8004D8A0(s32 cam, s32 index) {
    D_800AF220_camMotionHooks[index](cam);
}
