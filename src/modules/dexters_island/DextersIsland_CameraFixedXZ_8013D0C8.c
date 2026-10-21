#include "ctx.h"
#include "player.h"

typedef struct Unk8013D0C8 {
    u8 unk0[0xA]; // 0x00
    u16 eyeX;                           // 0x0A CameraActor.eye.vx
    s16 eyeY;                           // 0x0C CameraActor.eye.vy
    u16 eyeZ;                           // 0x0E CameraActor.eye.vz
    s16 unk10; // 0x10
    s16 atX;                            // 0x12 CameraActor.at.vx
    s16 atY;                            // 0x14 CameraActor.at.vy
    s16 atZ;                            // 0x16 CameraActor.at.vz
} Unk8013D0C8;

typedef struct Struct800E6E94 {
    u8 unk0[0x28]; // 0x00
    s32 posY;                           // 0x28 Zako.posY
    u8 unk2C[0xB4]; // 0x2C
    u32 flags;                          // 0xE0 Zako.flags (bit 4 = active)
} Struct800E6E94;

typedef struct ScratchVec {
    u8 unk0[0x10]; // 0x00
    s16 vx; // 0x10
    s16 vy; // 0x12
    s16 vz; // 0x14
} ScratchVec;

extern Player D_800EC2A0_player;
extern Struct800E6E94 D_800E6E94_zako5;
extern s32 D_80142A60_type71CamFlag;

extern void VectorNormalSS(s16 *, s16 *);

// D_800AF220_camMotionHooks[13] (062800 also has a function at 0x8013D0C8). This one belongs with ZakoAI_Type71 because it reads the D_80142A60_type71CamFlag flag that Type71 sets. While that flag is set and zako slot 5 (D_800E6E94_zako5) is active it follows slot 5's posY. Slot 5 holds the type 0x30 rider, which rises with the type 0x71 machine (room 0x1B) (seen in PCSX-Redux, in-game tests round 14).
void DextersIsland_CameraFixedXZ_8013D0C8(Unk8013D0C8 *cam) {
    s16 rel[3];
    Struct800E6E94 *p;
    s32 temp;
    s32 val;
    s32 base;
    s32 val2;

    p = &D_800E6E94_zako5;

    ((ScratchVec *)0x1F800000)->vx = D_800EC2A0_player.posX;
    ((ScratchVec *)0x1F800000)->vy = D_800EC2A0_player.posY;
    ((ScratchVec *)0x1F800000)->vz = D_800EC2A0_player.posZ;
    rel[0] = D_800EC2A0_player.posX - 0x4C4;
    rel[1] = D_800EC2A0_player.posY + 0x10D6;
    rel[2] = D_800EC2A0_player.posZ - 0xA4F;

    VectorNormalSS(rel, rel);

    cam->atY = (cam->atY * 7 + (cam->eyeY + (rel[1] + 0xA3E) / 2)) / 8;

    if (((p->flags >> 4) & 1) && (D_80142A60_type71CamFlag != 0)) {
        temp = cam->eyeY * 3 - 0x320;
        cam->eyeY = (temp + p->posY) / 4;
        if (cam->eyeY < -0x1156) {
            cam->eyeY = -0x1156;
        }

        val = cam->atY;
        base = p->posY;
        if (base - 0x80 < val) {
            val2 = val - 0x80;
            cam->atY = (val2 + base) / 2;
        }

        if (cam->atY < -0x1256) {
            cam->atY = -0x1256;
        }
    } else {
        cam->eyeY = (cam->eyeY * 3 - 0x1156) / 4;
    }

    cam->eyeX = 0x4C4;
    cam->eyeZ = 0xA4F;
    cam->atX = cam->eyeX + (rel[0] - 0x7C2) / 2;
    cam->atZ = cam->eyeZ + (rel[2] + 0x98B) / 2;
}
