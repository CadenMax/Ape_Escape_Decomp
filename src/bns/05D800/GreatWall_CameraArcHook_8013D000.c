#include "ctx.h"
#include "player.h"

typedef struct Unk800E6980 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
} Unk800E6980;

typedef struct SPad {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
} SPad;

extern Player D_800EC2A0_player;
extern Unk800E6980 D_800E6980_camZoneBox;
extern void Camera_GetAimPoint_8004B914(s32, s32, u16 *);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Camera_EaseAt_80047578(s32, s32, s32, s32);
extern void Camera_EaseEye_80047484(s32, s32, s32, s32);

// Camera motion hook through D_800AF220_camMotionHooks[1/4/5/6/10/12]; the same address is a different function in other modules (e.g. PrimitiveBeach_CameraHook_8013D000).
void GreatWall_CameraArcHook_8013D000(s32 arg0) {
    SPad *sp = (SPad *)0x1F800000;
    u16 aim[3];
    s32 angle;
    s32 ofs;
    s32 max;

    sp->unk10 = D_800EC2A0_player.posX;
    sp->unk12 = D_800EC2A0_player.posY;
    sp->unk14 = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(arg0, 2, aim);
    ofs = (D_800E6980_camZoneBox.unk0 - (s16)sp->unk10) + D_800E6980_camZoneBox.unk8;
    max = D_800E6980_camZoneBox.unk8 * 2;
    aim[1] += D_800E6980_camZoneBox.unkA;
    if (max < ofs) {
        ofs = max - 1;
    } else if (ofs < 0) {
        ofs = 0;
    }
    angle = (ofs << 11) / (D_800E6980_camZoneBox.unk8 * 2);
    sp->unk8 = aim[0] + ((func_8002FC40(angle) * D_800E6980_camZoneBox.unk8) / 8 >> 12);
    sp->unkC = aim[2] - ((func_8002FB70(angle) * D_800E6980_camZoneBox.unkC) / 8 >> 12);
    sp->unk8 = D_800EC2A0_player.posX;
    sp->unkC = D_800EC2A0_player.posZ;
    sp->unkA = aim[1] - 0x1EA;
    Camera_EaseAt_80047578(arg0, 4, 4, 4);
    sp->unk0 = aim[0] + ((func_8002FC40(angle) * D_800E6980_camZoneBox.unk8) >> 12);
    sp->unk4 = aim[2] - ((func_8002FB70(angle) * D_800E6980_camZoneBox.unkC) >> 12);
    sp->unk2 = aim[1] - 0x400;
    Camera_EaseEye_80047484(arg0, 4, 4, 4);
}
