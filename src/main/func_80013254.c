#include "ctx.h"


typedef union {
    s32 w;
    s8 b[4];
    u8 ub[4];
} Stick;

typedef struct {
    /* 0x000 */ Stick unk0[40];
    /* 0x0A0 */ Stick unkA0;
    /* 0x0A4 */ u16 unkA4[40];
    /* 0x0F4 */ u8 unkF4[40];
    /* 0x11C */ u8 unk11C[40];
    /* 0x144 */ u16 unk144;
    /* 0x146 */ u16 unk146;
    /* 0x148 */ u8 pad148[2];
    /* 0x14A */ u8 unk14A;
    /* 0x14B */ u8 unk14B;
    /* 0x14C */ u8 pad14C[0xC];
    /* 0x158 */ s32 unk158;
    /* 0x15C */ s32 unk15C;
    /* 0x160 */ s32 unk160;
    /* 0x164 */ s32 unk164;
    /* 0x168 */ s32 unk168;
    /* 0x16C */ s32 unk16C;
    /* 0x170 */ u32 unk170;
    /* 0x174 */ u8 pad174[4];
    /* 0x178 */ u16 unk178;
    /* 0x17A */ u16 unk17A;
    /* 0x17C */ u8 pad17C[2];
    /* 0x17E */ u16 unk17E;
    /* 0x180 */ u16 unk180;
    /* 0x182 */ u16 unk182;
    /* 0x184 */ SVECTOR unk184;
    /* 0x18C */ SVECTOR unk18C;
    /* 0x194 */ SVECTOR unk194;
    /* 0x19C */ SVECTOR unk19C;
    /* 0x1A4 */ s32 unk1A4;
    /* 0x1A8 */ s32 unk1A8;
    /* 0x1AC */ s16 unk1AC;
    /* 0x1AE */ s16 unk1AE;
    /* 0x1B0 */ s16 unk1B0;
    /* 0x1B2 */ s16 unk1B2;
    /* 0x1B4 */ s16 unk1B4;
    /* 0x1B6 */ u8 pad1B6[2];
    /* 0x1B8 */ s16 unk1B8;
    /* 0x1BA */ s16 unk1BA;
    /* 0x1BC */ s16 unk1BC;
    /* 0x1BE */ s16 unk1BE;
    /* 0x1C0 */ s32 unk1C0;
} Pad;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[0x1E];
} PadBuf;

typedef struct {
    u8 pad0[0x812E];
    u16 unk812E;
    u8 pad8130[2];
    u16 unk8132;
} Game;

typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    u8 pad62[2];
    u16 unk64;
} Cam;

extern Pad D_800E53E0;
extern PadBuf D_800E5390[2];
extern PadBuf D_800E53B2;
extern s32 D_800E5554;
extern s32 D_800A8B38_demoPlaying;
extern Game D_800EC410;
extern Cam D_800EC2A0_player;
extern u8 D_800EC3F0[];
extern u8 D_800E5564[];

extern s32 func_8002B54C(s32);
extern s32 func_8002B618(s32, s32, s32);
extern void func_80012CA0(s32);
extern s32 Demo_NextInput_80013120(void);
extern void Game_Transition_8005D130(s32, s32, s32);
extern void func_800130D8(PadBuf *);
extern s32 func_800140D8(s32);
extern s32 func_80030200(SVECTOR *, void *);
extern s32 func_80014160(s32, s32);
extern void func_800300D0(void *, void *, void *);
extern void func_8001422C(s32);
extern int abs(int);
#define ABS(x) ((x) < 0 ? -(x) : (x))

void func_80013254(s32 arg0) {
    SVECTOR sv;
    s32 r;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 q;
    s32 cur;
    s32 prev;
    s32 d1;
    s32 d2;
    s32 sum;
    s32 a;
    s32 a2v;
    s32 b;
    s32 t;
    s32 x;
    s32 z;
    s8 *e;
    s8 *p;
    s8 *o;
    s8 *e1;
    s8 *p1;
    s32 fa;
    s32 fb;
    s32 r2;
    s32 t2;
    s32 sum8;
    s32 prev8;
    s32 n8;
    s32 k8;
    s8 *o8;
    PadBuf *pb;
    s32 *qw;
    s32 m;
    s32 v;
    s32 db;
    s32 nv;

    switch (func_8002B54C(0)) {
    case 0:
        func_80012CA0(0);
        break;
    case 1:
        if (!(D_800E5554 & 1)) {
            func_80012CA0(0);
        }
        break;
    case 2:
        if (D_800E5390[0].unk1 != 0x73) {
            D_800E5390[0].unk0 = 0xFF;
            D_800E5390[0].unk1 = 0;
        }
        break;
    case 6:
        if (D_800E5554 != 3) {
            func_80012CA0(1);
        } else if (func_8002B618(0, 1, 0) != 7) {
            func_80012CA0(0);
        }
        break;
    }
    if (D_800A8B38_demoPlaying != 0) {
        r = Demo_NextInput_80013120();
        if (r != 0) {
            Game_Transition_8005D130(r, D_800EC410.unk812E, D_800EC410.unk8132);
        }
    }
    pb = &D_800E53B2;
    D_800E53E0.unk146 = (pb->unk0 << 8) | pb->unk1;
    func_800130D8(pb);
    a = ~((pb->unk2 << 8) | pb->unk3);
    D_800E53E0.unk164 = D_800E53E0.unk15C ^ a;
    D_800E53E0.unk15C = a;
    if (D_800A8B38_demoPlaying == 0) {
        pb--;
        D_800E53E0.unk144 = (pb->unk0 << 8) | pb->unk1;
        func_800130D8(pb);
        a2v = ~((pb->unk2 << 8) | pb->unk3);
        if (arg0 & 2) {
            a2v = func_800140D8(a2v);
        }
        D_800E53E0.unk160 = D_800E53E0.unk158 ^ a2v;
        D_800E53E0.unk158 = a2v;
    }
    if ((t = D_800E53E0.unk158 & D_800E53E0.unk160) == 0) {
        if (D_800E53E0.unk1B8 > 16) {
            D_800E53E0.unk168 = D_800E53E0.unk158 & 0xF000;
            D_800E53E0.unk1B8 -= 4;
        } else {
            D_800E53E0.unk1B8++;
            D_800E53E0.unk168 = 0;
        }
    } else {
        D_800E53E0.unk1B8 = 0;
        D_800E53E0.unk168 = t;
    }
    if ((t2 = D_800E53E0.unk15C & D_800E53E0.unk164) == 0) {
        if (D_800E53E0.unk1BA > 16) {
            D_800E53E0.unk16C = D_800E53E0.unk15C & 0xF000;
            D_800E53E0.unk1BA -= 4;
        } else {
            D_800E53E0.unk1BA++;
            D_800E53E0.unk16C = 0;
        }
    } else {
        D_800E53E0.unk1BA = 0;
        D_800E53E0.unk16C = t2;
    }
    j = D_800E53E0.unk170;
    for (i = 40; i > 0; i--) {
        if (D_800E53E0.unkA4[(j + i) % 40] != 0) {
            break;
        }
    }
    i++;
    D_800E53E0.unk17E = 0;
    for (; i < 41; i++) {
        cur = (D_800E53E0.unk170 + i) % 40;
        if (D_800E53E0.unkA4[cur] != 0) {
            break;
        }
        sv.vx = (s8)D_800E53E0.unk0[cur].ub[0];
        sv.vz = (s8)D_800E53E0.unk0[cur].ub[1];
        sv.vy = 0;
        r2 = func_80030200(&sv, &D_800E53E0.unk18C) / 128;
        D_800E53E0.unk182 = r2;
        if (D_800E53E0.unk182 < 21) {
            D_800E53E0.unk182 = 0;
        } else {
            D_800E53E0.unk182 = r2 - 21;
        }
        D_800E53E0.unk182 = D_800E53E0.unk182 * 127 / 106;
        if (D_800E53E0.unk182 >= 128) {
            D_800E53E0.unk182 = 127;
        }
        D_800E53E0.unkF4[cur] = D_800E53E0.unk182;
        sv.vx = (s8)D_800E53E0.unk0[cur].ub[2];
        sv.vz = (s8)D_800E53E0.unk0[cur].ub[3];
        sv.vy = 0;
        r2 = func_80030200(&sv, &D_800E53E0.unk184) / 128;
        D_800E53E0.unk180 = r2;
        if (D_800E53E0.unk180 < 21) {
            D_800E53E0.unk180 = 0;
        } else {
            D_800E53E0.unk180 = r2 - 21;
        }
        D_800E53E0.unk180 = D_800E53E0.unk180 * 127 / 106;
        if (D_800E53E0.unk180 >= 128) {
            D_800E53E0.unk180 = 127;
        }
        D_800E53E0.unkA4[cur] = 1;
        e1 = D_800E53E0.unk0[cur].b;
        e1[0] = D_800E53E0.unk18C.vx * D_800E53E0.unk182 / 4096;
        e1[1] = D_800E53E0.unk18C.vz * D_800E53E0.unk182 / 4096;
        e1[2] = D_800E53E0.unk184.vx * D_800E53E0.unk180 / 4096;
        e1[3] = D_800E53E0.unk184.vz * D_800E53E0.unk180 / 4096;
        p1 = D_800E53E0.unk0[(cur + 39) % 40].b;
        m = e1[2] * p1[3] - e1[3] * p1[2];
        D_800E53E0.unk1A8 = m;
        switch (D_800E53E0.unk178) {
        case 0:
        case 2:
        case 4:
        case 8:
            if (D_800E53E0.unk180 == 0) {
                D_800E53E0.unk178 = 0;
            } else if (D_800E53E0.unk180 >= 125) {
                D_800E53E0.unk178 = 8;
            } else if (D_800E53E0.unk180 >= 71) {
                D_800E53E0.unk178 = 4;
            } else {
                D_800E53E0.unk178 = 2;
            }
            break;
        default:
            D_800E53E0.unk178 = 0;
            break;
        }
        e = D_800E53E0.unk0[cur].b;
        p = D_800E53E0.unk0[(cur + 39) % 40].b;
        m = e[0] * p[1] - e[1] * p[0];
        D_800E53E0.unk1A4 = m;
        switch (D_800E53E0.unk17A) {
        case 0:
            if (D_800E53E0.unk182 >= 125) {
                nv = (cur + 38) % 40;
                o = D_800E53E0.unk0[nv].b;
                j = e[0] - p[0];
                db = e[1] - p[1];
                d1 = j * j + db * db;
                j = o[0] - p[0];
                db = o[1] - p[1];
                j = j * j + db * db;
                if (j < d1) {
                    j = d1;
                }
                if (j >= 901) {
                    D_800E53E0.unk17A = 8;
                    D_800E53E0.unk17E |= 8;
                } else {
                    D_800E53E0.unk17A = 4;
                    D_800E53E0.unk17E |= 4;
                }
            }
            D_800E53E0.unk1B4 = 0;
            break;
        case 4:
        case 8:
            D_800E53E0.unk17A = 0x80;
            D_800E53E0.unk1B4 = 0;
            break;
        case 0x10:
        case 0x20:
            sum = 0;
            prev = func_80014160(D_800E53E0.unk0[cur].b[0], D_800E53E0.unk0[cur].b[1]);
            for (k = 1; k < 30; k++) {
                q = (cur - k + 40) % 40;
                o8 = D_800E53E0.unk0[q].b;
                n = func_80014160(o8[0], o8[1]);
                if (n - prev == 1 || n - prev == -3) {
                    sum += (30 - k) / 4;
                }
                if (n - prev == -1 || n - prev == 3) {
                    sum -= (30 - k) / 4;
                }
                prev = n;
            }
            if (sum > 7) {
                v = 0x10;
            } else if (sum < -7) {
                D_800E53E0.unk17A = 0x20;
                D_800E53E0.unk1B4 = sum;
                break;
            } else {
                v = 0x80;
            }
            D_800E53E0.unk17A = v;
            D_800E53E0.unk1B4 = sum;
            break;
        case 0x80:
            x = e[0];
            z = e[1];
            if (abs(x) + abs(z) < 70) {
                D_800E53E0.unk17A = 0;
                break;
            }
            sum = 0;
            prev8 = func_80014160(x, z);
            for (k8 = 1; k8 < 30; k8++) {
                q = (cur - k8 + 40) % 40;
                o8 = D_800E53E0.unk0[q].b;
                n8 = func_80014160(o8[0], o8[1]);
                if (n8 - prev8 == 1 || n8 - prev8 == -3) {
                    sum += (30 - k8) / 4;
                }
                if (n8 - prev8 == -1 || n8 - prev8 == 3) {
                    sum -= (30 - k8) / 4;
                }
                prev8 = n8;
            }
            if (abs(sum) >= 15) {
                if (sum <= 0) {
                    D_800E53E0.unk17A = 0x20;
                    D_800E53E0.unk1B4 = sum;
                    break;
                }
                v = 0x10;
            } else {
                v = 0x80;
            }
            D_800E53E0.unk17A = v;
            D_800E53E0.unk1B4 = sum;
            break;
        default:
            D_800E53E0.unk17A = 0;
            break;
        }
        if (arg0 & 1) {
            func_800300D0(D_800EC3F0, &D_800E53E0.unk184, &D_800E53E0.unk194);
            func_800300D0(D_800EC3F0, &D_800E53E0.unk18C, &D_800E53E0.unk19C);
            sv.vx = D_800EC2A0_player.unk60;
            sv.vy = 0;
            sv.vz = D_800EC2A0_player.unk64;
            func_80030200(&sv, &sv);
            D_800E53E0.unk1B2 = (sv.vx * D_800E53E0.unk194.vz - sv.vz * D_800E53E0.unk194.vx) / 4096;
            D_800E53E0.unk1B0 = (sv.vx * D_800E53E0.unk194.vx + sv.vz * D_800E53E0.unk194.vz) / 4096;
            if (D_800E53E0.unk1C0 != 0) {
                goto other;
            }
            D_800E53E0.unk1AE = (sv.vx * D_800E53E0.unk19C.vz - sv.vz * D_800E53E0.unk19C.vx) / 4096;
            D_800E53E0.unk1AC = (sv.vx * D_800E53E0.unk19C.vx + sv.vz * D_800E53E0.unk19C.vz) / 4096;
            goto chain;
        dir2:
            D_800E53E0.unkA4[cur] = 2;
            goto next;
        dir4:
            D_800E53E0.unkA4[cur] = 4;
            goto next;
        dir8:
            D_800E53E0.unkA4[cur] = 8;
            goto next;
        dir40:
            D_800E53E0.unkA4[cur] = 0x40;
            goto next;
        dir10:
            D_800E53E0.unkA4[cur] = 0x10;
            goto next;
        dir20:
            D_800E53E0.unkA4[cur] = 0x20;
            goto next;
        other:
            D_800E53E0.unk1AE = -D_800E53E0.unk18C.vx;
            D_800E53E0.unk1AC = D_800E53E0.unk18C.vz;
        chain:
            do {
            if (D_800E53E0.unk1AC > 2896 && (D_800E53E0.unk17A & 0xC)) goto dir2;
            if (D_800E53E0.unk1AE < -2896 && (D_800E53E0.unk17A & 0xC)) goto dir4;
            if (D_800E53E0.unk1AE > 2896 && (D_800E53E0.unk17A & 0xC)) goto dir8;
            if (D_800E53E0.unk1AC < -2896 && (D_800E53E0.unk17A & 0xC)) goto dir40;
            if (D_800E53E0.unk1A4 > 2845) goto dir10;
            if (D_800E53E0.unk1A4 < -2845) goto dir20;
            D_800E53E0.unkA4[cur] = 1;
            } while (0);
        }
    next:
        D_800E53E0.unk11C[cur] = D_800E53E0.unk17A;
    }
    fb = fa = 0;
    for (i = 0; i < 39; i++) {
        s8 *e2, *p2;
        u32 w;
        s32 nw, nw2;
        w = D_800E53E0.unk170 + i;
        nw = w % 40;
        e2 = D_800E53E0.unk0[nw].b;
        nw2 = (D_800E53E0.unk170 + i + 1) % 40;
        p2 = D_800E53E0.unk0[nw2].b;
        fa += abs(e2[0] - p2[0]);
        fa += abs(e2[1] - p2[1]);
        fb += abs(e2[2] - p2[2]);
        fb += abs(e2[3] - p2[3]);
    }
    D_800E53E0.unk1BC = fa;
    D_800E53E0.unk1BE = fb;
    if (D_800E53E0.unk14A == 0 || --D_800E53E0.unk14A == 0) {
        func_8001422C(0);
    }
    if (D_800E53E0.unk14B == 0 || --D_800E53E0.unk14B == 0) {
        func_8001422C(1);
    }
    qw = &D_800E53E0.unkA0.w;
    *qw = D_800E53E0.unk0[D_800E53E0.unk170].w;
}
