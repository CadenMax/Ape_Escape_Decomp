#include "ctx.h"

typedef struct Obj {
    s8 pad0[0xE];
    s16 unkE;
    s8 pad10[0x22];
    s16 unk32;
    s8 pad34[4];
} Obj;

typedef struct Snd {
    s16 unk0;
    s16 unk2;
} Snd;

typedef struct Ctrl {
    s8 pad0[8];
    s32 unk8;
    s8 padC[8];
    s32 unk14;
} Ctrl;

typedef struct Ent {
    s8 pad0[0x16];
    s16 unk16;
    s8 pad18[8];
} Ent;

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Arg;

typedef struct Glob {
    u32 unk0;
    s8 pad4[0x812A];
    u16 unk812E;
    s8 pad8130[2];
    u16 unk8132;
    s8 pad8134[0xE0];
    Obj *unk8214;
} Glob;

extern Glob D_800EC410;
extern s16 D_800EC388;
extern Ctrl D_800E7940;
extern s32 D_800E7948;
extern Snd D_801434C0;
extern Snd D_801434C4;
extern s16 D_801434CC;
extern s16 D_801434CE;
extern s16 D_801434D0;
extern Ent *D_800B4E24;

extern s32 func_8005DCA8(Glob *);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Player_Damage_8005E720(s32);
extern void Game_Transition_8005D130(s32, s32, s32);
extern void func_80011F6C(s32);
extern void Sound_StopLoop_800881A8(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32, Obj *);

s32 func_801415E0(Arg *arg0) {
    Obj *obj;
    s16 e;

    obj = &D_800EC410.unk8214[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        if ((obj->unk32 == arg0->unk8) && (D_800E7948 >= -0xFF) && (func_8005DCA8(&D_800EC410) != 0)) {
            Pad_Vibrate_8001418C(0, 1, 3);
            Camera_Shake_80048A20(1);
            Player_Damage_8005E720(1);
            if (D_800EC388 <= 0) {
                arg0->unk2 = 1;
                arg0->unk6 = 0;
                Game_Transition_8005D130(0xA, D_800EC410.unk812E, D_800EC410.unk8132);
                if (D_800EC410.unk0 & 1) {
                    func_80011F6C(0xD);
                } else {
                    func_80011F6C(0xF);
                }
                D_801434CC = 1;
                D_801434CE = 0;
                D_801434D0 = 0;
                if (D_800E7940.unk8 < 0) {
                    D_800E7940.unk14 -= 0x80;
                } else {
                    D_800E7940.unk14 = -0x80;
                    D_800E7940.unk8 = -0x80;
                    if (D_801434C0.unk2 != 0) {
                        Sound_StopLoop_800881A8(0x50AD, D_801434C0.unk0);
                        D_801434C0.unk2 = 0;
                    }
                    if (D_801434C4.unk2 != 0) {
                        Sound_StopLoop_800881A8(0x50AE, D_801434C4.unk0);
                        D_801434C4.unk2 = 0;
                    }
                }
            } else {
                Sound_PlaySE_800878D0(0x8B);
            }
            obj = &D_800EC410.unk8214[arg0->unkA];
            e = obj->unkE;
            if (e >= 0) {
                D_800B4E24[e].unk16 = 0;
                Effect_Spawn_80069918(0x102, obj);
                Sound_PlaySE_800878D0(0x4D);
                Sound_PlaySE_800878D0(0x5F);
            }
        }
        break;
    case 1:
        if ((++arg0->unk6 % 10) == 0) {
            Camera_Shake_80048A20(1);
            if (obj->unkE >= 0) {
                Effect_Spawn_80069918(0x102, obj);
                Sound_PlaySE_800878D0(0x4D);
                Sound_PlaySE_800878D0(0x5F);
            }
        }
        if (arg0->unk6 >= 0x1F) {
            arg0->unk2 = 2;
        }
        if (D_800E7940.unk8 == 0) {
            D_800E7940.unk14 = -0x80;
            D_800E7940.unk8 = -0x80;
            if (D_801434C0.unk2 != 0) {
                Sound_StopLoop_800881A8(0x50AD, D_801434C0.unk0);
                D_801434C0.unk2 = 0;
            }
            if (D_801434C4.unk2 != 0) {
                Sound_StopLoop_800881A8(0x50AE, D_801434C4.unk0);
                D_801434C4.unk2 = 0;
            }
        }
        break;
    case 2:
        if ((++arg0->unk6 % 10) == 0) {
            Camera_Shake_80048A20(1);
            if (obj->unkE >= 0) {
                Effect_Spawn_80069918(0x102, obj);
                Sound_PlaySE_800878D0(0x4D);
                Sound_PlaySE_800878D0(0x5F);
            }
        }
        if (D_800E7940.unk8 == 0) {
            D_800E7940.unk14 = -0x80;
            D_800E7940.unk8 = -0x80;
            if (D_801434C0.unk2 != 0) {
                Sound_StopLoop_800881A8(0x50AD, D_801434C0.unk0);
                D_801434C0.unk2 = 0;
            }
            if (D_801434C4.unk2 != 0) {
                Sound_StopLoop_800881A8(0x50AE, D_801434C4.unk0);
                D_801434C4.unk2 = 0;
            }
        }
        break;
    }
    return 0;
}
