#include "ctx.h"

typedef struct Actor {
    char pad0[0x24];
    s32 x, y, z;
    char pad30[0x5E - 0x30];
    s16 frame;
    char pad60[0x80 - 0x60];
    u8 state, mode;
    char pad82[0x96 - 0x82];
    s16 speed;
    char pad98[4];
    s16 homeY;
    char pad9E[0xC8 - 0x9E];
    u8 count;
    char padC9[6];
    u8 command;
    char padD0[0x10];
    u32 flags;
} Actor;

extern s32 D_80143898;
extern void func_8013FE88(Actor *);
extern void func_8013D0A0(void);
extern void func_8013D0AC(void);
extern void func_8013D0BC(void);
extern void func_8013FCB4(Actor *);
extern void func_8013FDD0(Actor *);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern s32 func_8013FD00(Actor *);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void Camera_Shake_80048A20(s32);
extern void func_8005B8A0(s32, s32, s32);

void func_8013FFA8(Actor *a) {
    if (!((a->flags >> 3) & 1)) {
        func_8013FE88(a);
        func_8013D0A0();
        a->flags |= 8;
    }
    if (a->command == 4) {
        a->mode = 0;
        func_8013FCB4(a);
        a->y = -0xA00;
        a->command = 0;
    } else {
        switch (a->state) {
        case 1:
            if (Player_WithinXZ_80057114(a->x, a->z, 0x800)) {
                func_8013D0AC();
                a->state = 5;
            }
            break;
        case 2:
            if (D_80143898) {
                a->state = 3;
                a->count = 12;
            }
            break;
        case 3:
            a->speed += 3;
            a->y += a->speed;
            if (a->y > a->homeY) {
                a->y = a->homeY;
                a->speed = 0;
                a->state = 4;
                Obj_Countdown_800558AC(a, 150);
                Obj_PlaySE_80055424(a, 0xB7);
                func_8013D0AC();
                Camera_Shake_80048A20(1);
            }
            break;
        case 4:
            if (!func_8013FD00(a) && !Obj_Countdown_800558AC(a, -1)) {
                a->state = 5;
            }
            break;
        case 5: {
            s32 bottom;
            a->speed -= 2;
            a->y += a->speed;
            bottom = a->homeY - 2000;
            if (a->y < bottom) {
                a->state = 2;
                a->y = bottom;
                D_80143898 = 0;
                a->count = 0;
                func_8013D0BC();
            }
            break;
        }
        case 6:
            if (a->y > a->homeY - 2000) {
                a->speed -= 2;
                a->y += a->speed;
            } else {
                a->y = a->homeY - 2000;
            }
            func_8005B8A0(13, 0, 0);
            a->frame = 1;
            break;
        }
        func_8013FDD0(a);
    }
}
