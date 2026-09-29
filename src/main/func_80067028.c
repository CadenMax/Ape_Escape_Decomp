#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0x24 - 0xC];
    u16 unk24;
    u16 unk26;
} Obj;

typedef struct {
    u8 pad0[8];
    SVECTOR v8;
    SVECTOR v10;
    VECTOR v18;
} Scr;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x50 - 0x30];
    u32 unk50;
    u8 pad54[0x5E - 0x54];
    u16 unk5E;
    s16 unk60;
    s16 pad62;
    s16 unk64;
    u8 pad66[0x70 - 0x66];
    u32 unk70;
    u8 pad74[0xE8 - 0x74];
    s16 unkE8;
    s16 unkEA;
    u8 padEC[3];
    u8 unkEF;
    u8 unkF0;
    u8 unkF1;
    u8 padF2[0xFE - 0xF2];
    s16 unkFE;
    u8 pad100[0x108 - 0x100];
    s32 unk108;
    s32 unk10C;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s32 unk11C;
    s32 unk120;
    s32 unk124;
    s32 unk128;
    s32 unk12C;
    u8 pad130[0x138 - 0x130];
    u16 unk138;
} Cam;

typedef struct {
    u8 pad0[0x8158];
    u16 unk8158;
} Gfx;

typedef struct {
    u8 pad0[0x32];
    u8 unk32;
    u8 pad33[0x38 - 0x33];
    u8 unk38;
    u8 pad39[0x46 - 0x39];
    u8 unk46;
} Unk6990;

typedef struct {
    u16 unk0;
    u16 unk2;
} Pair;

extern s16 D_800EC38A;
extern Cam D_800EC2A0_player;
extern s16 D_800F4E8E;
extern u8 D_800EC390;
extern Gfx D_800EC410;
extern Unk6990 D_800E6990_cameraCtl;
extern u8 D_800EC38F;
extern s16 D_800EC388;
extern s32 D_800B0344[];
extern Pair D_800B0330[];

extern void Player_SetState_80064268(s32);
extern void func_800689CC(s32);
extern void func_8006BFE4(void);
extern void func_8007B3D4(s32);
extern Obj *func_800721D0(s32);
extern void func_800301BC(VECTOR *, SVECTOR *);
extern void func_80048768(void);
extern void func_8004B530(void);
extern void func_80048450(void);
extern void Sound_PlaySE_800878D0(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Player_Damage_8005E720(s32);
extern void func_800663B8(void);
extern void func_80066494(void);
extern void func_80066078(void);
extern void func_8006C320(void);
extern void func_8006C348(s32);
extern void func_8006C264(void);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Camera_Shake_80048A20(s32);

s32 func_80067028(void) {
    Scr *scr = (Scr *)0x1F800000;
    Cam *c;
    Obj *o;
    Unk6990 *m;
    s32 n;
    s32 t;
    u16 s5;
    u16 s6;
    s32 k;
    s32 s1;
    s32 s2; s32 s3;
    s32 a; s32 a_g6;
    s32 b;
    s32 a_g2, b_g2;
    s32 a_g3, b_g3;
    s32 a_g4, b_g4;
    s32 a_g5, b_g5;
    s32 code;
    u32 k2;

    t = D_800EC38A - 1;
    if (t >= 0) {
        if (t < 0x97) {
            n = t;
        } else {
            n = 0x96;
        }
    } else {
        n = 0;
    }
    D_800EC2A0_player.unkEA = n;
    if (D_800EC2A0_player.unk5E == 0x4D) {
        if (--D_800EC2A0_player.unkF1 == 0) {
            D_800EC2A0_player.unk124 = 0xFFF80000;
            Player_SetState_80064268(0x2B);
            func_800689CC(0xB);
            func_8006BFE4();
        }
        return 0;
    }
    if ((D_800EC2A0_player.unk70 & 0xF0) == 0xD0 || D_800EC2A0_player.unk5E == 0x4C || D_800EC2A0_player.unk5E == 0x22 || D_800F4E8E > 0) {
        D_800EC390 = 0;
        goto ret0;
    }
    if (D_800EC410.unk8158 == 0xA) {
        switch (D_800EC2A0_player.unk50 >> 28) {
        case 4:
        case 5:
        case 11:
            func_8007B3D4(0);
            break;
        }
    }
    c = &D_800EC2A0_player;
    if (c->unkE8 <= 0) {
        return 0;
    }
    switch (c->unk50 >> 28) {
    default:
        c->unkF0 = 0;
        goto ret0;
    case 4:
    case 5:
        if ((c->unk138 >> 12) == 1) {
            return 0;
        }
        if (c->unk12C < c->unk28 + 0x20) {
            return 0;
        }
        o = func_800721D0((u16)c->unk50 & 0xFFF);
        scr->v18.vx = o->unk0 - c->unk24;
        scr->v18.vy = 0;
        scr->v18.vz = o->unk8 - c->unk2C;
        func_800301BC(&scr->v18, &scr->v8);
        { s32 x = scr->v8.vx; s32 z;
        c->unk10C = 0;
        z = scr->v8.vz;
        c->unk108 = -(x << 3);
        c->unk110 = -(z << 3); }
        if (c->unk5E == 0x24) {
            goto ret0;
        }
        c->unk124 = 0;
        Player_SetState_80064268(0x24);
        return 0;
    case 11:
        break;
    }
    o = func_800721D0((u16)c->unk50 & 0xFFF);
    m = &D_800E6990_cameraCtl;
    s5 = o->unk26;
    s6 = o->unk24;
    if (m->unk38 == 1) {
        func_80048768();
    }
    if (m->unk46 == 1) {
        func_8004B530();
    }
    if (m->unk32 == 1) {
        func_80048450();
    }
    switch (s6 & 0xFF00) {
    case 0x600:
        Player_SetState_80064268(0x2F);
        Sound_PlaySE_800878D0(0x4A);
        Pad_Vibrate_8001418C(0, 1, 5);
        goto r2;
    case 0xA00:
        if ((c->unk70 & 0xF0) == 0xD0 || c->unk5E == 0x4C) {
            return 1;
        }
        c->unkFE = 0x3C;
        Player_Damage_8005E720(1);
        Pad_Vibrate_8001418C(1, 0xF0, 5);
        switch (D_800EC410.unk8158) {
        case 6:
            if (c->unkE8 <= 0) {
                func_80066494();
            }
            goto J;
        case 5:
            if (c->unkE8 <= 0) {
                func_800663B8();
            }
        J:
            func_80066078();
            func_800689CC(8);
            goto r2;
        }
        func_8006BFE4();
        Player_SetState_80064268(0x4B);
        Sound_PlaySE_800878D0(0x42);
        func_800689CC(9);
        goto r1;
    case 0xB00:
        func_8007B3D4(7);
    r1:
        return 1;
    }
    if ((s5 & 0x3FFF) != 0x100) {
        func_8006C320();
    }
    c = &D_800EC2A0_player;
    if (c->unkF0 == 0) {
        Player_Damage_8005E720(s6 & 0xF);
    }
    if ((k = c->unk5E) < 0x1D) {
        if (k >= 0x1B) {
            if (c->unkEF++ >= 6) {
                s5 = 0x202;
            }
        } else {
            D_800EC38F = 0;
        }
    } else {
        D_800EC38F = 0;
    }
    switch (s6 & 0xFF00) {
    case 0x300:
        func_8006C348(1);
        func_800689CC(0xB);
        Sound_PlaySE_800878D0(0x34);
        break;
    case 0x200:
        func_8006C348(2);
        func_800689CC(0xB);
        Sound_PlaySE_800878D0(0x33);
        break;
    case 0x400:
        func_8006C348(3);
        Sound_PlaySE_800878D0(0x35);
        break;
    }
    {
    Cam *cc = &D_800EC2A0_player;
    scr->v18.vx = o->unk0 - cc->unk24;
    scr->v18.vy = 0;
    scr->v18.vz = o->unk8 - cc->unk2C;
    }
    if (scr->v18.vx != 0 || scr->v18.vz != 0) {
        func_800301BC(&scr->v18, &scr->v10);
    }
    switch (D_800EC410.unk8158) {
    case 6:
        if (D_800EC388 <= 0) {
            func_80066494();
        }
        func_80066078();
        func_800689CC(8);
        goto end;
    case 5:
        if (D_800EC388 <= 0) {
            func_800663B8();
        }
        func_80066078();
        func_800689CC(8);
        goto end;
    default:
        switch (s5 & 0x3F00) {
        case 0x100: {
            Cam *cc;
            { s32 *t = D_800B0344;
            k2 = s5 & 0xFF;
            s3 = t[k2]; }
            cc = &D_800EC2A0_player;
            if ((cc->unk70 & 0xF0) == 0xC0) {
                Player_SetState_80064268(0x4C);
                func_8006C264();
                a_g2 = -(scr->v10.vx << 4);
                b_g2 = -(scr->v10.vz << 4);
                cc->unk114 = a_g2;
                cc->unk120 = a_g2;
                cc->unk11C = b_g2;
                cc->unk128 = b_g2;
                func_80066078();
                if (s6 & 0xF) {
                    func_800689CC(8);
                }
            } else {
                if (k2 < 2) {
                    Player_SetState_80064268(0x1C);
                } else {
                    Player_SetState_80064268(0x1B);
                    func_800689CC(8);
                }
                a_g3 = -scr->v10.vx * s3;
                b_g3 = -scr->v10.vz * s3;
                D_800EC2A0_player.unk114 = a_g3;
                D_800EC2A0_player.unk120 = a_g3;
                D_800EC2A0_player.unk11C = b_g3;
                D_800EC2A0_player.unk128 = b_g3;
            }
            D_800EC2A0_player.unk60 = scr->v10.vx;
            D_800EC2A0_player.unk64 = scr->v10.vz;
            if (s3 == 0) {
                Sound_PlaySE_800878D0(0x5B);
            }
            goto end;
        }
        case 0x400:
            s1 = D_800B0330[s5 & 0xFF].unk2;
            s2 = D_800B0330[s5 & 0xFF].unk0;
            a = scr->v10.vx * func_8002FC40(s1);
            c = &D_800EC2A0_player;
            c->unk114 = -(a / 4096) * s2;
            c->unk11C = -(scr->v10.vz * func_8002FC40(s1) / 4096) * s2;
            a_g4 = -s2 * func_8002FB70(s1);
            c->unk120 = c->unk114;
            c->unk128 = c->unk11C;
            {
            s16 x = -scr->v10.vx;
            s16 z = -scr->v10.vz;
            c->unk60 = x;
            c->unk64 = z;
            }
            c->unk118 = a_g4;
            c->unk124 = a_g4;
            Player_SetState_80064268(0x2B);
            Sound_PlaySE_800878D0(0x5F);
            goto end;
        default:
            c = &D_800EC2A0_player;
            if ((c->unk70 & 0xF0) == 0xC0) {
                Player_SetState_80064268(0x4C);
                func_8006C264();
                a_g5 = -(scr->v10.vx << 4);
                b_g5 = -(scr->v10.vz << 4);
                c->unk114 = a_g5;
                c->unk120 = a_g5;
                c->unk11C = b_g5;
                c->unk128 = b_g5;
                func_80066078();
            } else {
                s1 = D_800B0330[s5 & 0xFF].unk2;
                s2 = D_800B0330[s5 & 0xFF].unk0;
                c->unk114 = -(scr->v10.vx * func_8002FC40(s1) / 4096) * s2;
                c->unk11C = -(scr->v10.vz * func_8002FC40(s1) / 4096) * s2;
                a_g6 = -s2 * func_8002FB70(s1);
                {
                s32 t1 = c->unk114;
                s32 t2 = c->unk11C;
                s16 x = scr->v10.vx;
                s16 z = scr->v10.vz;
                c->unk120 = t1;
                c->unk128 = t2;
                c->unk60 = x;
                c->unk64 = z;
                }
                c->unk118 = a_g6;
                c->unk124 = a_g6;
                Player_SetState_80064268(0x1D);
                Sound_PlaySE_800878D0(0x5F);
            }
            code = 9;
            break;
        }
        break;
    }
call:
    func_800689CC(code);
end:
    Pad_Vibrate_8001418C(1, 0xF0, 5);
    Camera_Shake_80048A20(0);
r2:
    return 1;
ret0:
    return 0;
}
