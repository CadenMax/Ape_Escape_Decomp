#include "ctx.h"
#include "player.h"

typedef struct {
    char pad0[0xA];
    s16 unkA;
    char pad1[2];
    s16 unkE;
    char pad2[2];
    s16 unk12;
    char pad3[2];
    s16 unk16;
} Entity;

typedef struct {
    u8 b[8];
} Bytes8;

extern Player D_800EC2A0_player;

extern void Camera_GetAimPoint_8004B914(Entity *, s32, SVECTOR *);
extern s32 func_80030200(SVECTOR *, SVECTOR *);
extern void func_800A3820(void *, s32, s32);
extern s32 func_800303E0(s32);
extern void Camera_EaseAt_80047578(Entity *, s32, s32, s32);
extern void Camera_EaseEye_80047484(Entity *, s32, s32, s32);

// A camera script selects it with op 23 (CameraActor.unk3 = 10). When the eye comes within 1400 of the aim point, it also moves the actor's eye and at X/Z onto that line.
void DinosaurValley_CameraFaceZone_80140B0C(Entity *arg0) {
    SVECTOR pos;
    SVECTOR dir;
    SVECTOR sp20;
    SVECTOR sp28;
    SVECTOR *sc = (SVECTOR *)0x1F800000;
    s32 dist;
    s32 scale;
    s32 len;

    sc[2].vx = D_800EC2A0_player.posX;
    sc[2].vy = D_800EC2A0_player.posY;
    sc[2].vz = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(arg0, 2, &pos);
    dir.vy = 0;
    dir.vx = pos.vx - sc[2].vx;
    dir.vz = pos.vz - sc[2].vz;
    func_80030200(&dir, &dir);
    func_800A3820(&sp28, 0, 8);
    sp28.vx = sc[2].vx - pos.vx;
    sp28.vz = sc[2].vz - pos.vz;
    *(Bytes8 *)&sp20 = *(Bytes8 *)&sp28;
    scale = 2000;
    dist = func_800303E0(sp20.vx * sp20.vx + sp20.vz * sp20.vz);
    if (dist >= 1001) {
        scale = dist * 2;
    }
    if (scale >= 0xD49) {
        scale = 0xD48;
    }
    sc[1].vx = pos.vx - ((dir.vx * scale / 4) >> 12);
    sc[1].vy = sc[2].vy - 0x82;
    sc[1].vz = pos.vz - ((dir.vz * scale / 4) >> 12);
    sc[0].vx = pos.vx - ((dir.vx * scale) >> 12);
    sc[0].vy = sc[2].vy - 0x35C;
    sc[0].vz = pos.vz - ((dir.vz * scale) >> 12);
    Camera_EaseAt_80047578(arg0, 8, 8, 8);
    Camera_EaseEye_80047484(arg0, 8, 0x10, 8);
    func_800A3820(&sp28, 0, 8);
    sp28.vx = arg0->unkA - pos.vx;
    sp28.vz = arg0->unkE - pos.vz;
    *(Bytes8 *)&sp20 = *(Bytes8 *)&sp28;
    len = func_80030200(&sp20, &sp20);
    if (len < 1960000) {
        arg0->unk12 = (pos.vx + sp20.vx * 350) >> 12;
        arg0->unk16 = (pos.vz + sp20.vz * 350) >> 12;
        arg0->unkA = (pos.vx + sp20.vx * 1400) >> 12;
        arg0->unkE = (pos.vz + sp20.vz * 1400) >> 12;
    }
}
