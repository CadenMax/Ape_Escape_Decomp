#include "ctx.h"
#include "player.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct Struct8008A9FC {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 unk10;
    u8 pad11;
    u8 unk12;
    u8 pad13;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
} Struct8008A9FC;

typedef struct PathNode {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} PathNode;

typedef struct StructB4E24 {
    u32 *unk0;
    u8 unk4[0xC];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 unk16[0x6];
    MATRIX *unk1C;
} StructB4E24;

typedef struct StructEC410 {
    u8 unk0[0x8158];
    u16 unk8158;
    u8 pad815A[0x821C - 0x815A];
    PathNode *unk821C;
} StructEC410;

typedef struct RcCar {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x58 - 0x30];
    s16 unk58;
    u8 pad5A[0x60 - 0x5A];
    s16 unk60;
    s16 pad62;
    s16 unk64;
} RcCar;

extern StructEC410 D_800EC410;
extern StructB4E24 *D_800B4E24;

extern void func_8008AB4C(Struct8008A9FC *, Vec3s16 *, s16);
extern s16 func_80088ACC(Struct8008A9FC *);

extern Player D_800EC2A0_player;
extern RcCar D_800F5AE0_rcCar;
extern s16 D_800EC2F8;
extern void func_80066EEC(Struct8008A9FC *, s16 *);
extern void func_80066E88(s32, s32, s32, s32, s32, s32);
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_800147F0(SVECTOR *, MATRIX *);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

s32 func_80089E4C(Struct8008A9FC *arg0, s16 arg1) {
    Vec3s16 d;
    SVECTOR r;
    u16 type;
    s32 t0;
    PathNode *node;
    Player *c;
    RcCar *c2;
    s16 cid;
    s16 x;
    s16 y;
    s16 z;

    if (arg0->unk22 < 0) {
        return 0;
    }
    node = &D_800EC410.unk821C[arg0->unk22];
    t0 = arg0->unk12;
    x = node->unk0;
    y = node->unk2;
    z = node->unk4;
    d.x = x - arg0->unk0;
    d.y = y - arg0->unk2;
    d.z = z - arg0->unk4;
    cid = arg1;
    func_8008AB4C(arg0, &d, cid);
    type = t0;
    if (type == 0xE) {
        arg0->unk24 += d.x;
        arg0->unk26 += d.y;
        arg0->unk28 += d.z;
        if (D_800EC410.unk8158 == 6 && D_800EC2F8 == cid) {
            func_80066EEC(arg0, &arg0->unk24);
        }
    }
    if ((arg0->unk10 == 0x3B || arg0->unk10 == 0x59) && D_800EC410.unk8158 == 5 && D_800EC2F8 == arg1) {
        if (arg0->unk10 == 0x3B) {
            func_80066E88(x, y, z, arg0->unk6, arg0->unk8, 1);
        } else {
            func_80066E88(x, y, z, arg0->unk6, arg0->unk8, 0);
        }
    }
    if (arg0->unkE >= 0) {
        D_800B4E24[arg0->unkE].unk10 = x;
        D_800B4E24[arg0->unkE].unk12 = y;
        D_800B4E24[arg0->unkE].unk14 = z;
        if ((*D_800B4E24[arg0->unkE].unk0 & 0xF) == 3) {
            if (type == 8) {
                r.vx = (-node->unk6 / 100 << 12) / 360;
                r.vy = (-node->unk8 / 100 << 12) / 360;
                r.vz = (-node->unkA / 100 << 12) / 360;
                func_8002FCE0(&r, D_800B4E24[arg0->unkE].unk1C);
                cid = arg1;
                c = &D_800EC2A0_player;
                if (c->unk58 == cid) {
                    c->dir.vx = func_8002FC40(-r.vy);
                    c->dir.vz = func_8002FB70(-r.vy);
                    c->posX = D_800B4E24[arg0->unkE].unk10;
                    c->posZ = D_800B4E24[arg0->unkE].unk14;
                }
                c2 = &D_800F5AE0_rcCar;
                if (c2->unk58 == cid) {
                    c2->unk60 = func_8002FC40(-r.vy);
                    c2->unk64 = func_8002FB70(-r.vy);
                    c2->unk24 = D_800B4E24[arg0->unkE].unk10;
                    c2->unk2C = D_800B4E24[arg0->unkE].unk14;
                }
            } else {
                r.vx = (node->unk6 << 12) / arg0->unk2A;
                r.vy = (node->unk8 << 12) / arg0->unk2C;
                r.vz = (node->unkA << 12) / arg0->unk2E;
                func_800147F0(&r, D_800B4E24[arg0->unkE].unk1C);
                if (D_800EC2A0_player.unk58 == arg1) {
                    D_800EC2A0_player.posY += arg0->unk8 - node->unk8;
                    D_800EC2A0_player.posX = (D_800EC2A0_player.posX < (s16)arg0->unk0) ? D_800EC2A0_player.posX + (arg0->unk6 - node->unk6) : D_800EC2A0_player.posX - (arg0->unk6 - node->unk6);
                    D_800EC2A0_player.posZ = (D_800EC2A0_player.posZ < arg0->unk4) ? D_800EC2A0_player.posZ + (arg0->unkA - node->unkA) : D_800EC2A0_player.posZ - (arg0->unkA - node->unkA);
                }
                if (D_800F5AE0_rcCar.unk58 == arg1) {
                    D_800F5AE0_rcCar.unk28 += arg0->unk8 - node->unk8;
                    D_800F5AE0_rcCar.unk24 = (D_800F5AE0_rcCar.unk24 < (s16)arg0->unk0) ? D_800F5AE0_rcCar.unk24 + (arg0->unk6 - node->unk6) : D_800F5AE0_rcCar.unk24 - (arg0->unk6 - node->unk6);
                    D_800F5AE0_rcCar.unk2C = (D_800F5AE0_rcCar.unk2C < arg0->unk4) ? D_800F5AE0_rcCar.unk2C + (arg0->unkA - node->unkA) : D_800F5AE0_rcCar.unk2C - (arg0->unkA - node->unkA);
                }
            }
        }
    }
    arg0->unk0 = x;
    arg0->unk2 = y;
    arg0->unk4 = z;
    if (type == 0xC) {
        arg0->unk6 = node->unk6;
        arg0->unk8 = node->unk8;
        arg0->unkA = node->unkA;
    }
    arg0->unk20 = func_80088ACC(arg0);
    {
        s16 nx = D_800EC410.unk821C[arg0->unk22].unkE;
        arg0->unk32++;
        arg0->unk22 = nx;
    }
    if (node->unkC <= 0) {
        arg0->unk32 = 0;
    }
    return 0;
}
