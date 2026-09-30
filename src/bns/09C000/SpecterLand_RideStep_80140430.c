#include "ctx.h"
#include "game.h"

typedef struct {
    s16 x, y, z;
    s16 rx, ry, rz;
    s16 unkC;
    s16 unkE;
} Node;

typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 padC[8];
    s32 unk14;
    u8 pad18[4];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    u8 pad2C[8];
    s32 unk34;
    s32 unk38;
} Base;

typedef struct {
    s16 handle;
    s16 active;
} Snd;

typedef struct {
    s16 a;
    s16 b;
} Vol;

typedef struct {
    u8 pad0[0x22];
    s16 unk22;
    u8 pad24[0xE];
    u16 unk32;
    u8 pad34[2];
    s16 unk36;
} Obj;

extern Game D_800EC410_game;
extern Base D_800E7940_rideCar;
extern s16 D_80142C3C_vibeStrength;
extern s16 D_80142C3E_vibeLength;
extern Snd D_801434C0_rollSEA;
extern Snd D_801434C4_rollSEB;
extern Vol D_800B4E70;
extern s32 D_800EC2D4_playerMoveY;
extern s16 D_801434D2_noHop;

extern s32 func_800303E0(s32);
extern void Sound_SetSEPitch_80087D00(s32, s32, s32);
extern s16 Sound_PlayLoopedTracked_80088590(s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Sound_StopLoop_800881A8(s32, s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);

// One node per frame. Pressing jump while riding (moveY < 0, set by RidePlayerUpdate) hops the car: y offset -0x80 then gravity 0x10/frame, loops 0x50AD/0x50AE stop in the air and restart on landing (SE 0x19, Camera_Shake). A hop inside the 'P' marker's 15-node window takes the branch track, whose end returns to the marker's other node.
s32 SpecterLand_RideStep_80140430(Obj *o) {
    Node *cur;
    Node *nxt;
    s32 d;
    s32 n;
    s32 i;

    if (D_80142C3E_vibeLength == 0) {
        D_80142C3C_vibeStrength = 0x6E;
        D_80142C3E_vibeLength = 2;
    } else {
        D_80142C3C_vibeStrength = 0;
        D_80142C3E_vibeLength--;
    }
    i = o->unk22;
    cur = &((Node *)D_800EC410_game.pathNodes)[i];
    nxt = &((Node *)D_800EC410_game.pathNodes)[o->unk22 = cur->unkE];
    o->unk32++;
    if (D_800E7940_rideCar.unk1C == -1) {
        if (nxt->unkC <= 0) {
            o->unk32 = 0;
        } else if ((s16)o->unk32 >= D_800E7940_rideCar.unk20 && D_800E7940_rideCar.unk20 + 15 >= (s16)o->unk32 &&
                   D_800E7940_rideCar.unk20 >= 0 && D_800E7940_rideCar.unk8 != 0) {
            D_80142C3C_vibeStrength = 0xF0;
            D_80142C3E_vibeLength = 5;
            o->unk22 = D_800E7940_rideCar.unk28;
            D_800E7940_rideCar.unk1C = 0;
        }
    } else if (nxt->unkC <= 0) {
        D_80142C3C_vibeStrength = 0xF0;
        o->unk22 = D_800E7940_rideCar.unk24;
        D_800E7940_rideCar.unk1C = -1;
        D_80142C3E_vibeLength = 5;
        d = (s16)(((Node *)D_800EC410_game.pathNodes)[o->unk22].y - ((Node *)D_800EC410_game.pathNodes)[i].y);
        if (d > 0) {
            D_800E7940_rideCar.unk8 -= d;
        }
    }
    if (D_801434C0_rollSEA.active != 0 && D_800E7940_rideCar.unk8 == 0) {
        n = func_800303E0((cur->x - nxt->x) * (cur->x - nxt->x) + (cur->y - nxt->y) * (cur->y - nxt->y) +
                          (cur->z - nxt->z) * (cur->z - nxt->z));
        D_800E7940_rideCar.unk38 = n;
        D_800B4E70.b = D_800B4E70.a + (n - D_800E7940_rideCar.unk34) * 12;
        if (D_800B4E70.b >= 0x2000) {
            D_800B4E70.b = 0x1FFF;
        }
        if (D_800B4E70.b < 0) {
            D_800B4E70.b = 0;
        }
        if (D_800B4E70.a != D_800B4E70.b) {
            Sound_SetSEPitch_80087D00(0xAD, D_801434C0_rollSEA.handle, D_800B4E70.b);
        }
        D_800E7940_rideCar.unk34 = D_800E7940_rideCar.unk38;
        D_800B4E70.a = D_800B4E70.b;
    }
    if (D_800E7940_rideCar.unk8 < 0) {
        D_80142C3C_vibeStrength = 0;
        D_800E7940_rideCar.unk14 += 0x10;
        D_800E7940_rideCar.unk8 += D_800E7940_rideCar.unk14;
        if (D_800E7940_rideCar.unk8 >= 0) {
            D_800E7940_rideCar.unk8 = 0;
            D_800E7940_rideCar.unk14 = 0;
            if (D_801434C0_rollSEA.active == 0) {
                D_801434C0_rollSEA.handle = Sound_PlayLoopedTracked_80088590(0, 0x50AD);
                Sound_SetSEPitch_80087D00(0xAD, D_801434C0_rollSEA.handle, D_800B4E70.b);
                D_801434C0_rollSEA.active = 1;
                D_800B4E70.a = 0x1000;
                D_800B4E70.b = 0x1000;
                D_800E7940_rideCar.unk34 = 0;
            }
            if (D_801434C4_rollSEB.active == 0) {
                D_801434C4_rollSEB.handle = Sound_PlayLoopedTracked_80088590(0, 0x50AE);
                D_801434C4_rollSEB.active = 1;
            }
            Camera_Shake_80048A20(0);
            Sound_PlaySE_800878D0(0x19);
            D_80142C3C_vibeStrength = 0xF0;
            D_80142C3E_vibeLength = 5;
        }
    } else if (D_800EC2D4_playerMoveY < 0 && D_801434D2_noHop == 0 && o->unk36 != 4) {
        D_800E7940_rideCar.unk14 = -0x80;
        D_800E7940_rideCar.unk8 = -0x80;
        if (D_801434C0_rollSEA.active != 0) {
            Sound_StopLoop_800881A8(0x50AD, D_801434C0_rollSEA.handle);
            D_801434C0_rollSEA.active = 0;
        }
        if (D_801434C4_rollSEB.active != 0) {
            Sound_StopLoop_800881A8(0x50AE, D_801434C4_rollSEB.handle);
            D_801434C4_rollSEB.active = 0;
        }
    } else {
        D_800E7940_rideCar.unk8 = 0;
    }
    if (D_80142C3C_vibeStrength > 0 && D_800EC410_game.playerMode == 2) {
        Pad_Vibrate_8001418C(1, D_80142C3C_vibeStrength, D_80142C3E_vibeLength);
    }
    if (o->unk36 != 4) {
        D_800EC2D4_playerMoveY = 0;
    }
    return 0;
}
