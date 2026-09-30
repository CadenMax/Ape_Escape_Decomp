#include "ctx.h"

typedef struct Vec4s {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec4s;

typedef struct StructB8D80 {
    Vec4s unk0;
    SVECTOR v[3];
    s16 unk20;
    s16 unk22;
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
    u8 unk28;
    u8 unk29;
} StructB8D80;

typedef struct StructD154 {
    Vec4s unk0;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 unk16;
    u8 unk17;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} StructD154;

extern StructB8D80 D_800B8D80_eventCam;
extern void func_8002FCE0(SVECTOR *, MATRIX *);

void EventCam_Load_8004D154(StructD154 *arg0) {
    SVECTOR sp10;
    MATRIX sp18;
    SVECTOR *p0;
    SVECTOR *p1;
    SVECTOR *p2;
    s32 n;

    n = arg0->unkE;
    if (n == 0) {
        n = 1;
    }
    D_800B8D80_eventCam.unk20 = n + 1;
    D_800B8D80_eventCam.unk0 = arg0->unk0;
    p0 = &D_800B8D80_eventCam.v[0];
    p0->vx = (arg0->unk8 - D_800B8D80_eventCam.unk0.x) / n;
    p0->vy = (arg0->unkA - D_800B8D80_eventCam.unk0.y) / n;
    p0->vz = (arg0->unkC - D_800B8D80_eventCam.unk0.z) / n;

    func_8002FCE0((SVECTOR *)&arg0->unk10, &sp18);
    p1 = &D_800B8D80_eventCam.v[1];
    p1->vx = sp18.m[0][2];
    p1->vy = sp18.m[1][2];
    p1->vz = sp18.m[2][2];

    func_8002FCE0((SVECTOR *)&arg0->unk18, &sp18);
    sp10.vx = sp18.m[0][2];
    sp10.vy = sp18.m[1][2];
    sp10.vz = sp18.m[2][2];
    p2 = &D_800B8D80_eventCam.v[2];
    p2->vx = (sp10.vx - D_800B8D80_eventCam.v[1].vx) / n;
    p2->vy = (sp10.vy - D_800B8D80_eventCam.v[1].vy) / n;
    p2->vz = (sp10.vz - D_800B8D80_eventCam.v[1].vz) / n;
    D_800B8D80_eventCam.unk28 = arg0->unk16;
    D_800B8D80_eventCam.unk22 = 4;
}
