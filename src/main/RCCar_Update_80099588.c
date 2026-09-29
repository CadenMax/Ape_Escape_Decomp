#include "ctx.h"

typedef struct Vec8 {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec8;

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct Unk8005815CSub {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    Vec8 unk18;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Unk8005815CSub;

typedef struct Scratch99588 {
    u8 pad0[8];
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
} Scratch99588;

typedef struct Unk800F5AE0 {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 pad3C[0xA];
    u16 unk46;
    u8 pad48[0x8];
    u32 unk50;
    u8 pad54[0xC];
    Vec8 unk60;
    Vec3s16 unk68;
    s16 unk6E;
    s32 unk70;
    u16 unk74;
    u16 unk76;
    s16 unk78;
    u16 unk7A;
} Unk800F5AE0;

typedef struct Unk800EC2A0 {
    u8 pad0[0x60];
    u16 unk60;
    u16 unk62;
    u16 unk64;
    u8 pad66[0xE8 - 0x66];
    s16 unkE8;
    u8 padEA[0xF2 - 0xEA];
    s8 unkF2;
} Unk800EC2A0;

typedef struct Unk800E53E0 {
    u8 pad0[0x182];
    u16 unk182;
    u8 pad184[0x19C - 0x184];
    u8 unk19C[4];
} Unk800E53E0;

typedef struct Unk800EC410 {
    u32 unk0;
    u8 pad4[0x8158 - 4];
    u16 unk8158;
} Unk800EC410;

extern Unk800F5AE0 D_800F5AE0_rcCar;
extern Unk800EC2A0 D_800EC2A0_player;
extern Unk800E53E0 D_800E53E0;
extern Unk800EC410 D_800EC410;
extern s32 D_800F5B10;
extern s32 D_800F5B18;
extern u8 D_800F5B40[];

extern void Sound_PlaySE_800878D0(s32);
extern s32 func_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern Unk8005815CSub *func_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern s32 func_80079858(s32, s32, s32);
extern s32 func_8007CAA8(s32);
extern void func_8009954C(void);
extern void func_80070BD0(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_80085700(void *, Vec3s16 *, s32);
extern void func_80030200(Vec3s16 *, Vec3s16 *);
extern void func_80066CF0(void *, void *, s32);
extern s32 func_800463C4(s32, s32, s32);
extern void func_800A3820(void *, s32, s32);

// The RC Car (gadget 7) while it is out: Game_InGame calls it whenever
// D_800F5B50 is set. It drives D_800F5AE0_rcCar from the stick (magnitude
// D_800E53E0+0x182, direction +0x19C), registers it for collision (type 6) and
// spawns dust / plays sounds. From code; not yet seen at runtime.
void RCCar_Update_80099588(void) {
    Vec3s16 sp10;
    Vec8 sp18;
    Vec8 sp20;
    Scratch99588 *scr;
    Unk8005815CSub *p;
    s32 y;
    s32 vx;
    s32 vz;
    s32 idx;
    s32 state;
    s32 dx;
    s32 dz;
    s32 nx;
    s32 nz;

    if (D_800F5AE0_rcCar.unk70 == 0) {
        return;
    }
    if (D_800F5AE0_rcCar.unk34 < -0xE) {
        D_800F5AE0_rcCar.unk34 = -0xE;
    }
    D_800F5AE0_rcCar.unk34 += 7;
    if (D_800F5AE0_rcCar.unk78 > 0) {
        D_800F5AE0_rcCar.unk78--;
        D_800F5AE0_rcCar.unk30 = (s16)D_800EC2A0_player.unk60 >> 8;
        D_800F5AE0_rcCar.unk38 = (s16)D_800EC2A0_player.unk64 >> 8;
        return;
    }

    y = func_80043420(D_800F5AE0_rcCar.unk24, D_800F5AE0_rcCar.unk28, D_800F5AE0_rcCar.unk2C);
    if (D_800F5AE0_rcCar.unk28 >= y) {
        scr = (Scratch99588 *)0x1F8003F0;
        D_800F5AE0_rcCar.unk68.y = 0x200;
        D_800F5AE0_rcCar.unk68.x = -(s16)scr->unkC;
        D_800F5AE0_rcCar.unk68.z = -(s16)scr->unkE;
        func_80030200(&D_800F5AE0_rcCar.unk68, &D_800F5AE0_rcCar.unk68);
        if (scr->unk8 & 1) {
            idx = (scr->unk8 >> 1) & 7;
            if (idx < 4) {
                if (idx >= 0) {
                    sp10.x = D_800F5AE0_rcCar.unk24;
                    sp10.y = D_800F5AE0_rcCar.unk28;
                    sp10.z = D_800F5AE0_rcCar.unk2C;
                    Effect_Spawn_80069918(0x102, &sp10);
                    func_8009954C();
                    Sound_PlaySE_800878D0(0x79);
                }
            }
        }
    }

    if (func_8007CAA8(7) != 0 && D_800EC2A0_player.unkF2 == 7 && D_800EC2A0_player.unkE8 > 0) {
        if (D_800F5AE0_rcCar.unk28 >= y) {
            state = D_800EC410.unk8158;
            if (state < 4) {
                if (state != 0) {
                    vx = 0;
                    vz = vx;
                    goto dir_done;
                }
            }
            if (D_800E53E0.unk182 != 0) {
                func_80066CF0(&D_800E53E0.unk19C, &D_800F5B40, 0x155);
            }
            vx = D_800F5AE0_rcCar.unk60.x * D_800E53E0.unk182 / 12288;
            vz = D_800F5AE0_rcCar.unk60.z * D_800E53E0.unk182 / 12288;
dir_done:
            dx = (s16)((Scratch99588 *)0x1F8003F0)->unkC;
            dz = (s16)((Scratch99588 *)0x1F8003F0)->unkE;
            if (dx < -0x200 || dx > 0x200) {
                vx = D_800F5B10 + 0xE00 / dx;
            }
            if (dz < -0x200 || dz > 0x200) {
                vz = D_800F5B18 + 0xE00 / dz;
            }
        } else {
            vx = D_800F5AE0_rcCar.unk30;
            vz = D_800F5AE0_rcCar.unk38;
        }
        if (D_800F5AE0_rcCar.unk30 * D_800F5AE0_rcCar.unk30 + D_800F5AE0_rcCar.unk38 * D_800F5AE0_rcCar.unk38 >= 0x385) {
            p = func_80072280();
            if (p != 0) {
                p->unk0 = D_800F5AE0_rcCar.unk24;
                p->unk4 = D_800F5AE0_rcCar.unk28 - ((s16)D_800F5AE0_rcCar.unk46 / 2);
                p->unk8 = D_800F5AE0_rcCar.unk2C;
                p->unk20 = 0x50;
                p->unk18 = D_800F5AE0_rcCar.unk60;
                p->unk24 = 0x22;
                p->unk26 = 0x201;
                Collision_Set_80071EA4(6, p, &D_800F5AE0_rcCar);
            }
        }
    } else {
        vx = 0;
        vz = 0;
    }

    D_800F5AE0_rcCar.unk74 = D_800F5AE0_rcCar.unk76;
    D_800F5AE0_rcCar.unk76 = func_80079858(D_800F5AE0_rcCar.unk24, D_800F5AE0_rcCar.unk28, D_800F5AE0_rcCar.unk2C);
    if ((D_800F5AE0_rcCar.unk76 >> 12) == 1) {
        sp10.x = D_800F5AE0_rcCar.unk24;
        sp10.y = D_800F5AE0_rcCar.unk28;
        sp10.z = D_800F5AE0_rcCar.unk2C;
        if ((D_800F5AE0_rcCar.unk74 >> 12) != (D_800F5AE0_rcCar.unk76 >> 12)) {
            Effect_Spawn_80069918(0x100, &sp10);
            Sound_PlaySE_800878D0(0x72);
            D_800F5AE0_rcCar.unk7A = 0;
        }
        D_800F5AE0_rcCar.unk7A++;
        if ((s16)D_800F5AE0_rcCar.unk7A >= 0x1F) {
            Effect_Spawn_80069918(0x102, &sp10);
            Sound_PlaySE_800878D0(0x79);
            func_8009954C();
        } else if ((D_800EC410.unk0 & 7) == 0) {
            func_80070BD0(&D_800F5AE0_rcCar.unk24, 1, 0, 0x60);
        }
    }

    if ((D_800F5AE0_rcCar.unk50 >> 28) == 0xB) {
        Sound_PlaySE_800878D0(0x79);
        sp18.x = D_800F5AE0_rcCar.unk24;
        sp18.y = D_800F5AE0_rcCar.unk28;
        sp18.z = D_800F5AE0_rcCar.unk2C;
        Effect_Spawn_80069918(0x102, &sp18);
        sp20.x = 0;
        sp20.y = 0;
        sp20.z = 0;
        func_80085700(&sp18, (Vec3s16 *)&sp20, 6);
        func_8009954C();
    }

    if (D_800F5AE0_rcCar.unk34 < -7) {
        D_800F5AE0_rcCar.unk30 = (D_800F5AE0_rcCar.unk30 + vx) >> 2;
        D_800F5AE0_rcCar.unk38 = (D_800F5AE0_rcCar.unk38 + vz) >> 2;
        return;
    }

    nx = func_800463C4(D_800F5AE0_rcCar.unk30, vx, 4);
    nz = func_800463C4(D_800F5AE0_rcCar.unk38, vz, 4);
    D_800F5AE0_rcCar.unk30 = nx;
    D_800F5AE0_rcCar.unk38 = nz;
    if (((nx != vx) | (nz != vz)) != 0 && (D_800EC410.unk0 & 1) == 0) {
        func_800A3820(&sp20, 0, 8);
        sp20.x = D_800F5AE0_rcCar.unk24;
        sp20.y = D_800F5AE0_rcCar.unk28;
        sp20.z = D_800F5AE0_rcCar.unk2C;
        sp18 = sp20;
        Effect_Spawn_80069918(4, &sp18);
    }
}
