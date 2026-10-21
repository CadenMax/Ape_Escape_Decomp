#include "ctx.h"
#include "monkey.h"

typedef struct {
    s16 x, y, z;
} Vec3s16;

typedef struct {
    u16 x;
    s16 y;
    s32 a;
    s32 b;
} Out;


extern Monkey *D_800B4DC8_curMonkey;
extern u8 D_800F4670_cameraEye[];
extern u8 D_800E7980_viewMatrix[];
extern s32 Vec_DistanceXZ_800345F4(void *, void *);
extern void SetRotMatrix(void *);
extern void SetTransMatrix(void *);
extern s32 RotTransPers(Vec3s16 *, Out *, s32 *, s32 *);

s32 Monkey_IsOffscreen_80039404(void) {
    Vec3s16 pos;
    Out scr;
    s32 temp;
    u16 x;
    s32 y;
    s32 y2;
    u8 t;

    t = D_800B4DC8_curMonkey->state;
    if (t == 0 || t == 2) {
        return 1;
    }

    if (Vec_DistanceXZ_800345F4(&D_800B4DC8_curMonkey->posX, D_800F4670_cameraEye) >= 0x1771) {
        return 1;
    }

    SetRotMatrix(D_800E7980_viewMatrix);
    SetTransMatrix(D_800E7980_viewMatrix);
    pos.x = D_800B4DC8_curMonkey->posX;
    pos.y = D_800B4DC8_curMonkey->posY;
    pos.z = D_800B4DC8_curMonkey->posZ;
    temp = RotTransPers(&pos, &scr, &scr.a, &scr.b);
    x = scr.x;
    D_800B4DC8_curMonkey->screenX = x;
    y = scr.y;
    pos.x = D_800B4DC8_curMonkey->posX;
    pos.y = D_800B4DC8_curMonkey->posY - 0x190;
    pos.z = D_800B4DC8_curMonkey->posZ;
    RotTransPers(&pos, &scr, &scr.a, &scr.b);
    // y2 is never read; the s32 store makes scr.y a signed lh, needed for the byte match
    D_800B4DC8_curMonkey->screenY = y2 = scr.y;

    if ((u16)(x + 0x32) < 0x1E5 && (s16)y >= -0x19 && (s16)y < 0x11A && temp > 0) {
        return 0;
    }

    return 1;
}
