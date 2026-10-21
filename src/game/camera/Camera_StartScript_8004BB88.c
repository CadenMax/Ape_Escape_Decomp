#include "ctx.h"

typedef struct Unk800470EC {
    s32 unk00;
    s32 unk04;
} Unk800470EC;

extern void Camera_GetEye_800470EC(Unk800470EC *);
extern s32 Camera_Create_80047204(s32, Unk800470EC *);
extern void Camera_SetScript_8004BAF8(s32, s32, s32, s32);
extern void Camera_SetCurrent_80046DCC(s32);
extern s8 D_800E69AB_camScriptCam;

s32 Camera_StartScript_8004BB88(s32 id, s32 keepCur, s32 fromData) {
    Unk800470EC eye;
    s32 idx;

    Camera_GetEye_800470EC(&eye);
    idx = Camera_Create_80047204(4, &eye);
    Camera_SetScript_8004BAF8(idx, id, 0, fromData);

    if (keepCur == 0) {
        Camera_SetCurrent_80046DCC(idx);
        D_800E69AB_camScriptCam = idx;
    }

    return idx;
}
