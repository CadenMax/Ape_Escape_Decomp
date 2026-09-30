#include "ctx.h"
#include "camera.h"
#include "player.h"

typedef struct Obj {
    /* 0x000 */ s8 pad0[0xA];
    /* 0x00A */ s16 unkA;
    /* 0x00C */ s16 unkC;
    /* 0x00E */ s16 unkE;
    /* 0x010 */ s16 unk10;
    /* 0x012 */ s8 pad12[2];
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ s32 unk30;
} Obj;

typedef struct ScratchPad {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u8 pad06[2];
    /* 0x08 */ u16 unk08;
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ u16 unk0C;
    /* 0x0E */ u8 pad0E[2];
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u8 pad16[0x48 - 0x16];
    /* 0x48 */ u16 unk48;
    /* 0x4A */ u16 unk4A;
    /* 0x4C */ u16 unk4C;
} ScratchPad;

extern void Camera_GetAimPoint_8004B914(Obj *, s32, SVECTOR *);
extern void Camera_EaseAt_80047578(Obj *, s32, s32, s32);
extern void func_80030200(u16 *, u16 *);
extern void Camera_EaseEye_80047484(Obj *, s32, s32, s32);
extern Player D_800EC2A0_player;
extern CamZoneBox D_800E6980_camZoneBox;

#define SP ((ScratchPad *)0x1F800000)

// Stage camera motion hook at 0x8013D000 (D_800AF220_camMotionHooks entries 1/4/5/6/10/12): a follow-camera step, at = Spike - 0x100 in y, eye eased toward the Camera_GetAimPoint aim point 2.
void SpecterFactory_CameraHook_8013D000(Obj *cam) {
    SVECTOR aim;

    SP->unk10 = D_800EC2A0_player.posX;
    SP->unk12 = D_800EC2A0_player.posY;
    SP->unk14 = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(cam, 2, &aim);
    aim.vy += D_800E6980_camZoneBox.half.vy;
    SP->unk08 = SP->unk10;
    SP->unk0A = D_800EC2A0_player.posY - 0x100;
    SP->unk0C = SP->unk14;
    Camera_EaseAt_80047578(cam, 6, 6, 6);
    SP->unk00 = (aim.vx * 7 + (s16) SP->unk10) / 8;
    SP->unk02 = aim.vy - D_800E6980_camZoneBox.half.vy * 2;
    SP->unk48 = SP->unk10 - cam->unkA;
    SP->unk4A = 0;
    SP->unk4C = SP->unk14 - cam->unkE;
    func_80030200(&SP->unk48, &SP->unk48);
    SP->unk04 = SP->unk14 - (s16) SP->unk4C / 3;
    Camera_EaseEye_80047484(cam, 6, 6, 6);
}
