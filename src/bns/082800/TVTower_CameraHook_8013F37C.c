#include "ctx.h"
#include "player.h"

typedef struct ScratchPad {
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u16 unk08;
    u16 unk0A;
    u16 unk0C;
    u16 unk0E;
    u16 unk10;
    u16 unk12;
    u16 unk14;
} ScratchPad;

typedef struct LocalVec {
    s16 x;
    u16 y;
    s16 z;
} LocalVec;

extern Player D_800EC2A0_player;
extern u16 D_800E698A;

extern void Camera_GetAimPoint_8004B914(s32, s32, LocalVec *);
extern void Camera_EaseAt_80047578(s32, s32, s32, s32);
extern void Camera_EaseEye_80047484(s32, s32, s32, s32);

// Stage camera motion hook (D_800AF220_camMotionHooks entry 9 = 0x8013F37C): at = midpoint of Spike and the camera aim point, 0x190 above Spike; eye 0x800 to Spike's +x, another 0x190 up.
void TVTower_CameraHook_8013F37C(s32 cam) {
    ScratchPad *sp;
    LocalVec vec;

    sp = (ScratchPad *)0x1F800000;
    sp->unk10 = D_800EC2A0_player.posX;
    sp->unk12 = D_800EC2A0_player.posY;
    sp->unk14 = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(cam, 2, &vec);
    vec.y += D_800E698A;
    sp->unk08 = (vec.x + (s16)sp->unk10) / 2;
    sp->unk0A = D_800EC2A0_player.posY - 0x190;
    sp->unk0C = (vec.z + (s16)sp->unk14) / 2;
    Camera_EaseAt_80047578(cam, 6, 6, 6);
    sp->unk00 = sp->unk10 + 0x800;
    sp->unk04 = (vec.z * 3 + (s16)sp->unk14) / 4;
    sp->unk02 = sp->unk0A - 0x190;
    Camera_EaseEye_80047484(cam, 6, 2, 6);
}
