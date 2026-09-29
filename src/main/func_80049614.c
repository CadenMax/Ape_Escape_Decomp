#include "ctx.h"

typedef struct Scratch {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 pad6[2];
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u8 padE[2];
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u8 pad16[0x1A - 0x16];
    u16 unk1A;
    u8 pad1C[0x2C - 0x1C];
    s32 unk2C;
    u8 pad30[0x40 - 0x30];
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u8 pad46[0x60 - 0x46];
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    s32 unk70;
    u8 pad74[4];
    s32 unk78;
} Scratch;

typedef struct Cam {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[2];
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 pad18[2];
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    u8 pad20[0x30 - 0x20];
    u8 unk30;
    u8 unk31;
    u8 unk32;
    u8 unk33;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    s32 unk38;
    u8 pad3C[4];
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    u8 pad50[2];
    s16 unk52;
    u8 pad54[0x5A - 0x54];
    s16 unk5A;
    u8 pad5C[4];
    s32 unk60;
    u8 pad64[0x6C - 0x64];
    s16 unk6C;
    s16 unk6E;
    s32 unk70;
    s32 unk74;
    u8 pad78[0x80 - 0x78];
    u8 unk80;
} Cam;

typedef struct Game {
    u8 pad0[0x34];
    u16 unk34;
    u16 unk36;
    u8 pad38[0x3F - 0x38];
    u8 unk3F;
    u8 unk40;
    u8 pad41[0x47 - 0x41];
    u8 unk47;
    u8 unk48;
} Game;

typedef struct Gfx {
    u8 pad0[0x8100];
    s32 unk8100;
    u8 pad8104[0x812E - 0x8104];
    u16 unk812E;
    u8 pad8130[0x8158 - 0x8130];
    u16 unk8158;
} Gfx;

typedef struct Pad {
    u8 pad0[0xA2];
    s8 unkA2;
} Pad;

typedef struct Player {
    u8 pad0[0x5E];
    u16 unk5E;
    u8 pad60[0x70 - 0x60];
    s32 unk70;
} Player;

extern Game D_800E6990_cameraCtl;
extern s32 D_800E7980_viewMatrix[];
extern Gfx D_800EC410;
extern Pad D_800E53E0;
extern Player D_800EC2A0_player;
extern s8 D_800EC392_heldGadget;
extern u8 D_800E69D6;
extern u16 D_800EC2FE_playerState;

extern void func_8002FB20(s32 *);
extern void func_8002FB50(s32 *);
extern void func_80031350(SVECTOR *, s32 *, s32 *, s32 *);
extern s32 func_8006BA58(void);
extern void func_80048DF0(Cam *);
extern void func_8004925C(Cam *);
extern s32 RCCar_CameraFollows_8004A998(void);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s16 func_80043420(s32, s32, s32);
extern void func_800A3820(void *, s32, s32);
extern s32 func_800303E0(s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_8004AF98(Cam *);
extern void func_8004908C(Cam *, s32);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void func_80048F8C(Cam *);
extern int abs(int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

void func_80049614(Cam *cam, s32 mode) {
    Scratch *sc = (Scratch *)0x1F800000;
    SVECTOR v;
    SVECTOR n;
    SVECTOR s;
    SVECTOR t;
    s32 sxy;
    s32 flag;
    s16 dist;
    s16 ofsB;
    s16 ofsA;
    s32 flg;
    s32 k;
    s32 m;
    s32 d;
    s32 r;
    s32 dx;
    s32 dz;
    s16 px;
    s16 py;
    s16 pz;
    s16 sx;
    s16 sy;
    s16 sz;
    s32 i;
    Pad *pd;

    if (D_800E6990_cameraCtl.unk47 != 0) {
        return;
    }
    D_800E6990_cameraCtl.unk47 = 1;
    v.vx = sc->unk10;
    v.vy = sc->unk1A - 0x80;
    v.vz = sc->unk14;
    func_8002FB20(D_800E7980_viewMatrix);
    func_8002FB50(D_800E7980_viewMatrix);
    func_80031350(&v, &sxy, &flag, &flag);
    sc->unk60 = sxy & 0xFFFF;
    sc->unk64 = sxy >> 16;
    ofsA = cam->unk8;
    ofsB = cam->unk6;
    dist = cam->unk4;
    if (mode == 0) {
        if (D_800E6990_cameraCtl.unk3F != 0) {
            ofsB = D_800E6990_cameraCtl.unk34;
        }
        if (D_800E6990_cameraCtl.unk40 != 0) {
            dist = D_800E6990_cameraCtl.unk36;
        }
        if ((D_800EC2A0_player.unk70 & 0xF0) == 0x80) {
            ofsB = -0xDC;
            dist = 0x26C;
        }
        if (D_800EC410.unk8158 == 10) {
            dist = 0x2F8;
            ofsA = -0x32;
            ofsB = -0x64;
        } else if (func_8006BA58() != 0) {
            dist = 0x294;
            {
                s32 q = sc->unk6C;
                ofsA = q << 5;
                ofsB = -(q << 3);
            }
        }
    } else if (D_800E6990_cameraCtl.unk48 == 1) {
        ofsB = 0;
        ofsA = -0x8C;
    }
    func_80048DF0(cam);
    if (mode == 1) {
        if (sc->unk68 | sc->unk6C | sc->unk70) {
            cam->unk30 = 0;
            cam->unk31 += (cam->unk31 < 0xFF);
        } else {
            cam->unk31 = 0;
            cam->unk30 += (cam->unk30 < 0xFF);
        }
    }
    func_8004925C(cam);
    if (sc->unk78 >= -0xF9F && sc->unk78 < 0xF3C && ABS(cam->unk60) < 0x640 && cam->unk31 != 0 &&
        cam->unk32 == 0) {
        cam->unk4C = cam->unk4C * 63 / 64;
    }
    if (cam->unk80 != 0 && RCCar_CameraFollows_8004A998() != 0) {
        k = cam->unk80;
        if (k > 0) {
            if (k < 0x31) {
                m = k;
            } else {
                m = 0x30;
            }
        } else {
            m = 1;
        }
    } else if (cam->unk30 >= 0x12 && sc->unk78 < 0xF3C && D_800EC410.unk8158 != 10) {
        k = cam->unk30 - 0x12;
        if (k > 0) {
            if (k < 0x31) {
                m = k;
            } else {
                m = 0x30;
            }
        } else {
            m = 1;
        }
    } else {
        goto skip;
    }
    k = 0x40 - m;
    cam->unk4C = cam->unk4C * k / (k + 1);
skip:
    if (cam->unk34 != 0) {
        cam->unk34--;
        cam->unk4C = cam->unk4C * 15 / 16;
        if (ABS(cam->unk4C) < 0xB) {
            cam->unk34 = 0;
        }
    }
    if (cam->unk32 != 0 && (D_800EC2A0_player.unk70 & 0xF0) != 0x80) {
        cam->unk38 += dist - 0x80;
        cam->unk38 /= 2;
    } else if (D_800EC410.unk8158 == 10) {
        cam->unk38 = (cam->unk38 * 7 + dist) / 8;
    } else {
        if (cam->unk38 > dist + 0x100) {
            s32 t = cam->unk38 * 3 + 0x100;
            cam->unk38 = (t + dist) / 4;
        }
        if (cam->unk38 < dist - 0x100) {
            s32 t = cam->unk38 * 3 - 0x100;
            cam->unk38 = (t + dist) / 4;
        }
    }
    {
        s32 t = cam->unk4C + 0x1000;
        cam->unk40 = (cam->unk48 + t + cam->unk6E) % 0x1000;
    }
    if (cam->unk32 != 0) {
        cam->unk32--;
        d = (cam->unk70 - cam->unk74 + 0x1000) % 0x1000;
        if (d > 0x800) {
            d -= 0x1000;
        }
        d = d * 7 / 8;
        if (ABS(d) < 0xB) {
            cam->unk32 = 0;
        }
        {
            s32 t = d + 0x1000;
            cam->unk40 = cam->unk70 = (cam->unk74 + t) % 0x1000;
        }
    }
    flg = 0;
    if (sc->unk78 < 0x3E8 && ABS(sc->unk2C - cam->unkC) < 0x800) {
        pd = &D_800E53E0;
        if (abs(pd->unkA2) >= 0x33) {
        n.vx = cam->unkA - sc->unk10;
        n.vy = 0;
        n.vz = cam->unkE - sc->unk14;
        func_80030200(&n, &n);
        if (pd->unkA2 > 0) {
            s.vx = -n.vz;
            s.vz = n.vx;
        } else {
            s.vx = n.vz;
            s.vz = -n.vx;
        }
        px = sc->unk10 + s.vx / 12;
        pz = sc->unk14 + s.vz / 12;
        py = sc->unk1A - 0x80;
        sx = (cam->unkA - (s16)sc->unk10) / 4;
        sy = (cam->unkC - py) / 4;
        sz = (cam->unkE - (s16)sc->unk14) / 4;
        for (i = 0; i < 3; i++) {
            if (func_80043420(px, py, pz) < py - 0xC0) {
                flg = 1;
                break;
            }
            px += sx;
            py += sy;
            pz += sz;
        }
        }
    }
    do {
    if (sc->unk78 > 0x7D0 && cam->unk31 != 0) {
        func_800A3820(&t, 0, 8);
        t.vx = sc->unk10 - cam->unkA;
        t.vz = sc->unk14 - cam->unkE;
        s = t;
        func_80030200(&s, &s);
        if (func_80043420(cam->unkA - s.vx / 32, cam->unkC, cam->unkE - s.vz / 32) < cam->unkC) {
            cam->unk34 = 5;
            cam->unk36 = 0;
            cam->unk35 = 0;
            cam->unk37 = 0xFF;
        }
    }
    } while (0);
    if (flg != 0 && sc->unk78 < 0xDAC) {
        cam->unk34 = 8;
        cam->unk36 = 0;
        cam->unk35 = 0;
        cam->unk38 -= 0x258;
        if (cam->unk38 < 0) {
            cam->unk38 = 0;
        }
        cam->unk38 = cam->unk38 * 7 / 8 + 0x258;
    }
    if (flg == 0) {
        s16 e = sc->unk1A - cam->unk1C;
        if (e != 0 && abs(e) < 0x60 &&
            ((D_800EC2A0_player.unk70 & 0xF0) == 0x20 || (D_800EC2A0_player.unk70 & 0xF0) == 0x30 ||
             (D_800EC2A0_player.unk70 & 0xF0) == 0xA0 || D_800EC2A0_player.unk5E == 6)) {
            if (sc->unk78 > 0 && e < 0) {
                e = -e * 4;
            }
            cam->unk52 = -e / 2;
            cam->unk5A = e / 3;
        }
    }
    sc->unkA = sc->unk1A + (ofsA - 0x80);
    d = func_800303E0(sc->unk68 * sc->unk68 + sc->unk70 * sc->unk70);
    if (d > 0x20) {
        d = 0x20;
    }
    {
        s32 bx, bz;
        dx = (s16)sc->unk40 / 16 * d / 32;
        bx = dx;
        dz = (s16)sc->unk44 / 16 * d / 32;
        bz = dz;
        if (mode == 1) {
            bx = -dx;
            bz = -dz;
        }
        sc->unk8 = sc->unk10 + bx + sc->unk68 * d;
        sc->unkC = sc->unk14 + bz + sc->unk70 * d;
        k = dx;
        m = dz;
    }
    if ((D_800EC2A0_player.unk70 & 0xF0) == 0x50 && (r = sc->unk6C) > 0) {
        sc->unkA += r << 6;
    }
    if (sc->unk64 > 0xE0 && sc->unk6C > 0x20 && (D_800EC2A0_player.unk70 & 0xF0) != 0x40 && sc->unk78 < 0) {
        cam->unk38 = cam->unk38 * 7 / 8;
        if (cam->unk38 < 0x200) {
            cam->unk38 = 0x200;
        }
    }
    if ((s16)sc->unkA > 0 && D_800EC410.unk812E != 7) {
        sc->unkA = 0;
    }
    sc->unk0 = cam->unk12 + (func_8002FC40(cam->unk40) * cam->unk38 >> 12);
    sc->unk4 = cam->unk16 + (func_8002FB70(cam->unk40) * cam->unk38 >> 12);
    sc->unk2 = sc->unk1A + (ofsB - 0x80);
    if (D_800EC392_heldGadget == 3 && D_800E69D6 != 1) {
        func_8004AF98(cam);
    }
    if (cam->unk35 != 0) {
        cam->unk35--;
    }
    func_8004908C(cam, 0);
    if (cam->unk35 != 0) {
        if (cam->unk36 >= 5) {
            cam->unk38 -= 0x30;
            if (cam->unk38 < 0x180) {
                cam->unk38 = 0x180;
                if (cam->unkC < (s16)sc->unk1A - 0x60) {
                    cam->unk52 = 8;
                }
            }
            cam->unk4 = cam->unk38;
        }
        sc->unk0 = cam->unk12 + (func_8002FC40(cam->unk40) * cam->unk38 >> 12);
        sc->unk4 = cam->unk16 + (func_8002FB70(cam->unk40) * cam->unk38 >> 12);
        func_8004908C(cam, 1);
    }
    if (cam->unk34 == 0 && cam->unk4 < 0x460 && cam->unk37 >= 0xD) {
        cam->unk4 = (cam->unk4 * 3 + 0x460) / 4;
    }
    if (!(D_800EC410.unk8100 & 1) && cam->unk34 == 0) {
        sc->unk0 += sc->unk68 * 3 / 2;
        sc->unk4 += sc->unk70 * 3 / 2;
    }
    if ((D_800EC2A0_player.unk70 & 0xF0) == 0x50 && (r = sc->unk6C) > 0) {
        sc->unk2 -= r << 6;
    }
    if ((s16)sc->unk2 > 0) {
        sc->unk2 = 0;
    }
    if (D_800EC2FE_playerState == 0x2D) {
        sc->unk0 = sc->unk10 - (s16)sc->unk40 / 64;
        sc->unk4 = sc->unk14 - (s16)sc->unk44 / 64;
    }
    if (cam->unk33 != 0) {
        cam->unk12 = sc->unk10 + (s16)sc->unk40 / 16;
        cam->unk14 = (u16)(sc->unk1A + (ofsA - 0x80));
        cam->unk16 = sc->unk14 + (s16)sc->unk44 / 16;
    }
    cam->unk12 = ((s16)sc->unk8 + cam->unk12 * 31) / 32;
    cam->unk16 = ((s16)sc->unkC + cam->unk16 * 31) / 32;
    if ((D_800EC2A0_player.unk70 & 0xF0) == 0x40) {
        cam->unk14 = ((s16)sc->unkA + cam->unk14 * 31) / 32;
    } else {
        cam->unk14 = ((s16)sc->unkA + cam->unk14 * 15) / 16;
    }
    if (sc->unk64 < ((D_800EC2A0_player.unk70 & 0xF0) == 0x50 ? 0x30 : 0x20)) {
        if (sc->unk6C < 0) {
            cam->unk5A = sc->unk6C - 8;
        }
    }
    if (sc->unk64 > 0xE0 && sc->unk6C > 0) {
        cam->unk5A += sc->unk6C / 2;
        if (cam->unk5A > 0x60) {
            cam->unk5A = 0x60;
        }
    }
    cam->unk14 += cam->unk5A;
    cam->unk5A = cam->unk5A * 7 / 8;
    if (cam->unk33 != 0) {
        *(SVECTOR *)&cam->unkA = *(SVECTOR *)sc;
        n.vx = cam->unk12 - cam->unkA;
        n.vy = 0;
        n.vz = cam->unk16 - cam->unkE;
        func_80030200(&n, &n);
        cam->unk40 = Math_AngleXZ_80046360(-n.vx, -n.vz);
    } else {
        cam->unkA = ((s16)sc->unk0 + cam->unkA) / 2;
        cam->unkE = ((s16)sc->unk4 + cam->unkE) / 2;
        if ((D_800EC2A0_player.unk70 & 0xF0) == 0x40) {
            cam->unkC = ((s16)sc->unk2 + cam->unkC * 63) / 64;
        } else {
            cam->unkC = ((s16)sc->unk2 + cam->unkC * 31) / 32;
        }
        cam->unkC += cam->unk6C;
        cam->unkC += cam->unk52;
        cam->unk52 = cam->unk52 * 7 / 8;
    }
    if (D_800EC2FE_playerState != 0x2D) {
        func_80048F8C(cam);
    }
    {
        s32 x = cam->unk12 - cam->unkA;
        s32 z = cam->unk16 - cam->unkE;
        cam->unk1A = sc->unk10;
        cam->unk1C = sc->unk1A;
        cam->unk1E = sc->unk14;
        cam->unk38 = func_800303E0(x * x + z * z);
    }
    cam->unk33 = 0;
    cam->unk44 = cam->unk40;
}
