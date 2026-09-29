#include "ctx.h"

typedef struct {
    s16 type;
    s16 state;
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u8 pad12[6];
} Obj;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[8];
    s16 unkE;
    u8 pad10[8];
    u16 unk18;
    u8 pad1A[0x1E];
} Dev;

typedef struct {
    u8 data[0x20];
} Snd;

typedef struct {
    char pad0[0x8100];
    s32 unk8100;
    char pad8104[0x2A];
    u16 unk812E;
    char pad8130[0xE4];
    Dev *unk8214;
    char pad8218[0x10];
    Obj *unk8228;
} GameState;

extern GameState D_800EC410;
extern Snd *D_800B4E24;

extern void Sound_PlaySEAt_80087AF8(s32, Dev *);
extern void func_8008FD10(s32, Obj *);
extern void func_80015CE8(Snd *, s32);
extern void func_8013D358(s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void func_80052D0C(s32);
extern void EventCam_Start_8004D3BC(s32);

s32 func_8005B8A0(s32 cmd, s32 idx, s32 arg) {
    Obj *o;
    Dev *d;

    if (idx < 0)
        return -1;
    o = &D_800EC410.unk8228[idx];
    d = &D_800EC410.unk8214[o->unk4];
    switch (cmd) {
    case 0:
        break;
    case 1:
        if (o->type == 0x2B) {
            if (o->state == 4) {
                o->state = 5;
                Sound_PlaySEAt_80087AF8(0xB0, d);
            }
        } else if (o->state == 0) {
            func_8008FD10(o->unkC, o);
            o->state = 1;
            d->unk18 |= 0x8000;
            Sound_PlaySEAt_80087AF8(0x75, d);
            if (o->unk10 >= 0 && d->unkE >= 0)
                func_80015CE8(&D_800B4E24[d->unkE], o->unk10);
        }
        break;
    case 2:
        if (o->state == 0) {
            o->state = 1;
            o->unk6 = o->unkA;
            if (D_800EC410.unk812E == 0x29) {
                Sound_PlaySEAt_80087AF8(0xAC, d);
                func_8013D358(d->unk0, d->unk2, d->unk4);
            } else {
                Sound_PlaySEAt_80087AF8(0xAF, d);
            }
            Camera_Shake_80048A20(0);
            func_80052D0C(1);
        }
        break;
    case 3:
    case 4:
        if (o->state == 4)
            o->state = 5;
        else if (o->state == 1)
            o->state = 2;
        break;
    case 7:
        o->state = 1;
        EventCam_Start_8004D3BC(0);
        D_800EC410.unk8100 = 7;
        break;
    case 5:
        o->unk10 = 1;
        break;
    case 6:
        o->unkE = 1;
        break;
    case 11:
        if (o->state == 0)
            o->state = 1;
        break;
    case 9:
        if (arg == 0) {
    case 8:
            o->state = 1;
        } else if (arg == 1)
            o->state = 2;
        else if (arg == 2)
            o->state = 3;
        else if (arg == 3)
            o->state = 4;
        break;
    case 12:
    case 13:
    case 15:
        if (o->state == 4)
            o->state = 5;
        break;
    case 14:
        if (o->state == 0) {
            o->state = 1;
            o->unk6 = 0;
        }
        break;
    }
    return 0;
}
