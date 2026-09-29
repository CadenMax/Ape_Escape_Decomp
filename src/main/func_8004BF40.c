#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec4s;

typedef struct {
    s16 unk0;
    u16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 pad10[16];
} Node;

typedef struct {
    u8 pad0[0xA];
    Vec4s unkA;
    Vec4s unk12;
    u8 pad1A[0x88 - 0x1A];
    u16 unk88;
    u16 unk8A;
    u8 pad8C[0x93 - 0x8C];
    u8 unk93;
    u8 pad94[0xB0 - 0x94];
} Entity;

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} StructEC2A0;

typedef struct {
    u8 pad0[0x8260];
    Vec4s unk8260;
    Vec4s unk8268;
} StructEC410;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Struct6980;

typedef struct {
    u8 pad0[0xC];
    u8 unkC;
    u8 unkD;
    u8 padE[0x1B - 0xE];
    u8 unk1B;
    u8 pad1C[0x3F - 0x1C];
    u8 unk3F;
    u8 unk40;
    u8 unk41;
    u8 unk42;
    u8 pad43[0x4C - 0x43];
    Node *unk4C;
} Struct6990;

extern Struct6980 D_800E6980;
extern Struct6990 D_800E6990_cameraCtl;
extern u8 D_800E699D;
extern Entity *D_800B4E00_cameras;
extern StructEC2A0 D_800EC2A0_player;
extern StructEC410 D_800EC410;

extern void func_800A3820(void *, s32, s32);
extern s32 func_8004BDB8(Vec4s *);
extern void func_800472B0(s32);
extern void func_80046E08(void);
extern s32 func_8004BB88(s32, s32, s32);

void func_8004BF40(void) {
    Vec4s sp10;
    Vec4s sp18;
    Node *nodes;
    Node *p;
    Entity *e;
    s32 var_s1;
    s32 idx;
    s32 ret;
    u16 flags;

    func_800A3820(&sp18, 0, 8);
    sp18.unk0 = D_800EC2A0_player.unk24;
    sp18.unk2 = D_800EC2A0_player.unk28 - 0x80;
    sp18.unk4 = D_800EC2A0_player.unk2C;
    sp10 = sp18;
    nodes = D_800E6990_cameraCtl.unk4C;
    if (D_800E6990_cameraCtl.unkC != 0) {
        D_800E6990_cameraCtl.unkC--;
    }
    var_s1 = func_8004BDB8(&sp10);
    if (var_s1 == -1) {
        var_s1 = 0xFF;
    }
    if (var_s1 == D_800E6990_cameraCtl.unkD) {
        return;
    }
    if (D_800E6990_cameraCtl.unkC == 0) {
        D_800E6990_cameraCtl.unkC = 1;
    }
    if (D_800E6990_cameraCtl.unkC != 1) {
        return;
    }
    D_800E6990_cameraCtl.unkC = 0;
    if (var_s1 == 0xFF) {
        if (D_800E6990_cameraCtl.unkD != 0xFF) {
            p = &nodes[D_800E6990_cameraCtl.unkD];
            flags = p->unk2;
            if ((flags & 0xF) != 0) {
                if (((flags & 0x6000) == 0) || ((flags & 0x6000) == 0x6000)) {
                    func_800472B0(flags & 0xF);
                }
            }
            D_800E6990_cameraCtl.unk1B = 0xFF;
            D_800E6990_cameraCtl.unk3F = 0;
            D_800E6990_cameraCtl.unk40 = 0;
            D_800E6990_cameraCtl.unk42 = 0;
            func_80046E08();
        }
    } else {
        if (D_800E6990_cameraCtl.unkD != 0xFF) {
            p = &nodes[D_800E6990_cameraCtl.unkD];
            flags = p->unk2;
            if (((flags & 0xF) != 0) && ((flags & 0x6000) == 0)) {
                func_800472B0(flags & 0xF);
            }
        }
        D_800E6990_cameraCtl.unk3F = 0;
        D_800E6990_cameraCtl.unk40 = 0;
        D_800E6990_cameraCtl.unk42 = 0;
        D_800E6990_cameraCtl.unk1B = 0xFF;
        if (var_s1 >= 0) {
            D_800E6980.unk0 = nodes[var_s1].unk4;
            D_800E6980.unk2 = nodes[var_s1].unk6;
            D_800E6980.unk4 = nodes[var_s1].unk8;
            D_800E6980.unk8 = nodes[var_s1].unkA / 2;
            D_800E6980.unkA = nodes[var_s1].unkC / 2;
            D_800E6980.unkC = nodes[var_s1].unkE / 2;
        }
        if ((nodes[var_s1].unk2 & 0x8000) == 0) {
            nodes[var_s1].unk2 |= 0x8000;
        }
        idx = nodes[var_s1].unk2 & 0xF;
        if (idx != 0) {
            D_800E6990_cameraCtl.unk1B = idx;
            e = &D_800B4E00_cameras[D_800E6990_cameraCtl.unk1B];
            e->unk88 = e->unk8A;
            if ((nodes[var_s1].unk2 & 0x6000) == 0) {
                e->unkA = D_800EC410.unk8260;
                e->unk12 = D_800EC410.unk8268;
            }
        } else {
            if ((nodes[var_s1].unk2 & 0x6000) == 0x4000) {
                ret = func_8004BB88(nodes[var_s1].unk0, 1, 1);
            } else {
                ret = func_8004BB88(nodes[var_s1].unk0, 0, 1);
            }
            nodes[var_s1].unk2 = (nodes[var_s1].unk2 & 0xFFF0) | (ret & 0xF);
            D_800B4E00_cameras[ret].unk93 = var_s1;
        }
    }
    D_800E699D = var_s1;
}
