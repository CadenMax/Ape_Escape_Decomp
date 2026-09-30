#include "ctx.h"
#include "player.h"

typedef struct Obj {
    u8 unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 unk2E[0x60 - 0x2E];
    u8 unk60[0x94 - 0x60];
    u8 unk94[4];
} Obj;

extern Player D_800EC2A0_player;
extern u8 D_8014416C[];

extern void func_80030200(SVECTOR *a, SVECTOR *b);
extern void func_80059324(void *a, Obj *b, int c, SVECTOR *d);
extern void func_800702E4(void *a, u8 *b, int c, int d, void *e);
extern void Obj_PlaySE_80055424(Obj *a, int b);

void func_80140598(Obj *arg0) {
    SVECTOR sp18;
    int x;
    int y;
    int z;
    int dy;
    void *temp_s0;

    sp18.vx = D_800EC2A0_player.posX - arg0->unk24;
    dy = arg0->unk28;
    sp18.vy = D_800EC2A0_player.posY - dy - 0x34;
    sp18.vz = D_800EC2A0_player.posZ - arg0->unk2C;
    func_80030200(&sp18, &sp18);
    x = sp18.vx;
    if (x < 0) {
        x += 0xF;
    }
    y = sp18.vy;
    sp18.vx = x >> 4;
    if (y < 0) {
        y += 0xF;
    }
    z = sp18.vz;
    sp18.vy = y >> 4;
    if (z < 0) {
        z += 0xF;
    }
    temp_s0 = &arg0->unk94;
    sp18.vz = z >> 4;
    func_80059324(temp_s0, arg0, 2, &sp18);
    func_800702E4(temp_s0, D_8014416C, 1, 0, &arg0->unk60);
    Obj_PlaySE_80055424(arg0, 0xA0);
}
