#include "ctx.h"

typedef struct {
    u8 b[8];
} Blk8;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[0x23];
    u8 unk33;
    u8 pad34[0x5A];
    u8 unk8E;
    u8 pad8F[0x5];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    u8 pad9A[0x16];
} Entity;

typedef struct {
    u8 pad0[0xE];
    u8 unkE;
    u8 unkF;
    u8 pad10[0x8];
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    Blk8 unk1C;
    Blk8 unk24;
    u8 pad2C[0x2];
    u8 unk2E;
    u8 pad2F;
    s16 unk30;
    u8 unk32;
    u8 pad33[0x5];
    u8 unk38;
    u8 pad39[0x8];
    u8 unk41;
    u8 unk42;
    u8 pad43[0x3];
    u8 unk46;
} Struct6990;

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
    u8 pad26[0x6];
    s16 unk2C;
} StructEC2A0;

typedef struct {
    u8 pad0[0x8260];
    Blk8 unk8260;
    Blk8 unk8268;
} StructEC410;

extern Struct6990 D_800E6990_cameraCtl;
extern Entity *D_800B4E00_cameras;
extern StructEC2A0 D_800EC2A0_player;
extern StructEC410 D_800EC410;
extern void func_80046DCC(s32);
extern s32 func_8004A960(void);
extern s32 func_80049534(void);
extern void func_80030200(Vec3s *, Vec3s *);

void func_80046E08(void) {
    Vec3s sp10;
    Entity *ent;
    Entity *other;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    u8 cur;

    var_s1 = D_800E6990_cameraCtl.unk18;
    var_s2 = 1;
    if (D_800E6990_cameraCtl.unk1B != 0xFF) {
        var_s1 = D_800E6990_cameraCtl.unk1B;
        var_s2 = 4;
        if (D_800B4E00_cameras[var_s1].unk8E == 1) {
            var_s2 = 5;
        }
    }
    if (D_800E6990_cameraCtl.unk42 != 0) {
        var_s1 = D_800E6990_cameraCtl.unk18;
        var_s2 = 1;
    }
    if (D_800E6990_cameraCtl.unk38 == 1) {
        var_s1 = D_800E6990_cameraCtl.unk1A;
        var_s2 = 3;
    }
    if ((D_800E6990_cameraCtl.unk32 == 1 || D_800E6990_cameraCtl.unk46 == 1) && func_8004A960() == 0) {
        var_s1 = D_800E6990_cameraCtl.unk19;
        var_s2 = 2;
    }
    if (D_800E6990_cameraCtl.unk41 != 0) {
        var_s1 = D_800E6990_cameraCtl.unk1B;
        var_s2 = 4;
    }

    cur = D_800E6990_cameraCtl.unkE;
    if (cur == var_s1) {
        return;
    }
    var_s3 = 0;
    if (cur == D_800E6990_cameraCtl.unk19 || var_s1 == D_800E6990_cameraCtl.unk19) {
        var_s3 = 2;
    } else if (var_s2 == 3 || D_800E6990_cameraCtl.unkF == 3) {
        var_s3 = 3;
    } else if (var_s2 == 5) {
        other = &D_800B4E00_cameras[cur];
        ent = &D_800B4E00_cameras[var_s1];
        if (ent->unk33 != 0) {
            var_s3 = 3;
        } else {
            sp10.x = D_800EC2A0_player.unk24 - other->unkA;
            sp10.y = 0;
            sp10.z = D_800EC2A0_player.unk2C - other->unkE;
            func_80030200(&sp10, &sp10);
            if (ent->unk94 * sp10.x + ent->unk98 * sp10.z < 0) {
                return;
            }
        }
    } else if (var_s2 == 1 && (u8)(D_800E6990_cameraCtl.unkF - 4) < 2) {
        var_s3 = 1;
        func_80049534();
    }

    D_800E6990_cameraCtl.unk30 = 0x80;
    D_800E6990_cameraCtl.unk2E = var_s3;
    if (var_s2 == 4 && D_800E6990_cameraCtl.unk41 != 0) {
        D_800E6990_cameraCtl.unk30 = 0;
    }
    D_800E6990_cameraCtl.unk1C = D_800EC410.unk8260;
    D_800E6990_cameraCtl.unk24 = D_800EC410.unk8268;
    D_800E6990_cameraCtl.unkE = var_s1;
    D_800E6990_cameraCtl.unkF = var_s2;
    func_80046DCC(var_s1);
}
