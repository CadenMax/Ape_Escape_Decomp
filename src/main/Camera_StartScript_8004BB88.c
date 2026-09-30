#include "ctx.h"

typedef struct Unk800470EC {
    s32 unk00;
    s32 unk04;
} Unk800470EC;

extern void Camera_GetEye_800470EC(Unk800470EC *);
extern s32 Camera_Create_80047204(s32, Unk800470EC *);
extern void Camera_SetScript_8004BAF8(s32, s32, s32, s32);
extern void Camera_SetCurrent_80046DCC(s32);
extern s8 D_800E69AB_camZoneCam;

s32 Camera_StartScript_8004BB88(s32 arg0, s32 arg1, s32 arg2) {
    Unk800470EC sp10;
    s32 temp;

    Camera_GetEye_800470EC(&sp10);
    temp = Camera_Create_80047204(4, &sp10);
    Camera_SetScript_8004BAF8(temp, arg0, 0, arg2);
    if (arg1 == 0) {
        Camera_SetCurrent_80046DCC(temp);
        D_800E69AB_camZoneCam = temp;
    }
    return temp;
}
