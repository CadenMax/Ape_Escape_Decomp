#include "ctx.h"

typedef struct {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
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
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    s16 unk52;
    s16 unk54;
    s16 unk56;
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    s16 unk6E;
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    s16 unk82;
    s16 unk84;
    s16 unk86;
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    s16 unk8E;
    s16 unk90;
    s16 unk92;
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    s16 unkAA;
    s16 unkAC;
    s16 unkAE;
    s16 unkB0;
    s16 unkB2;
    s16 unkB4;
    s16 unkB6;
    s16 unkB8;
    s16 unkBA;
    s16 unkBC;
    s16 unkBE;
    s16 unkC0;
    s16 unkC2;
    s16 unkC4;
    s16 unkC6;
    s16 unkC8;
    s16 unkCA;
    s16 unkCC;
    s16 unkCE;
    s16 unkD0;
    s16 unkD2;
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    s16 unkDE;
    s16 unkE0;
    s16 unkE2;
    s16 unkE4;
    s16 unkE6;
    s16 unkE8;
    s16 unkEA;
    s16 unkEC;
    s16 unkEE;
    s16 unkF0;
    s16 unkF2;
    s16 unkF4;
    s16 unkF6;
    s16 unkF8;
    s16 unkFA;
    s16 unkFC;
    s16 unkFE;
    s16 unk100;
    s16 unk102;
    s16 unk104;
    s16 unk106;
    s16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
    s16 unk120;
    s16 unk122;
    s16 unk124;
    s16 unk126;
    s16 unk128;
    s16 unk12A;
    s16 unk12C;
    s16 unk12E;
    s16 unk130;
    s16 unk132;
    s16 unk134;
    s16 unk136;
    s16 unk138;
    s16 unk13A;
    s16 unk13C;
    s16 unk13E;
    s16 unk140;
    s16 unk142;
    s16 unk144;
    s16 unk146;
    s16 unk148;
    s16 unk14A;
    s16 unk14C;
    s16 unk14E;
    s16 unk150;
    s16 unk152;
    s16 unk154;
    s16 unk156;
    s16 unk158;
    s16 unk15A;
    s16 unk15C;
    s16 unk15E;
    s16 unk160;
    s16 unk162;
    s16 unk164;
    s16 unk166;
    s16 unk168;
    s16 unk16A;
    s16 unk16C;
    s16 unk16E;
    s16 unk170;
    s16 unk172;
    s16 unk174;
    s16 unk176;
    s16 unk178;
    s16 unk17A;
    s16 unk17C;
    s16 unk17E;
    s16 unk180;
    s16 unk182;
    s16 unk184;
    s16 unk186;
    s16 unk188;
    s16 unk18A;
    s16 unk18C;
    s16 unk18E;
    s16 unk190;
    s16 unk192;
    s16 unk194;
    s16 unk196;
    s16 unk198;
    s16 unk19A;
    s16 unk19C;
    s16 unk19E;
    s16 unk1A0;
    s16 unk1A2;
    s16 unk1A4;
    s16 unk1A6;
    s16 unk1A8;
    s16 unk1AA;
    s16 unk1AC;
    s16 unk1AE;
    s16 unk1B0;
    s16 unk1B2;
    s16 unk1B4;
    s16 unk1B6;
    s16 unk1B8;
    s16 unk1BA;
    s16 unk1BC;
    s16 unk1BE;
    s16 unk1C0;
    s16 unk1C2;
    s16 unk1C4;
    s16 unk1C6;
    s16 unk1C8;
    s16 unk1CA;
    s16 unk1CC;
    s16 unk1CE;
    s16 unk1D0;
    s16 unk1D2;
    s16 unk1D4;
    s16 unk1D6;
    s16 unk1D8;
    s16 unk1DA;
    s16 unk1DC;
    s16 unk1DE;
    s16 unk1E0;
    s16 unk1E2;
    s16 unk1E4;
    s16 unk1E6;
    s16 unk1E8;
    s16 unk1EA;
    s16 unk1EC;
    s16 unk1EE;
    s16 unk1F0;
    s16 unk1F2;
    s16 unk1F4;
    s16 unk1F6;
    s16 unk1F8;
    s16 unk1FA;
    s16 unk1FC;
    s16 unk1FE;
    s16 unk200;
    s16 unk202;
    s16 unk204;
    s16 unk206;
    s16 unk208;
    s16 unk20A;
    s16 unk20C;
    s16 unk20E;
    s16 unk210;
    s16 unk212;
    s16 unk214;
    u16 unk216;
    s16 unk218;
    s16 unk21A;
    s16 unk21C;
    s16 unk21E;
    s16 unk220;
    s16 unk222;
    s16 unk224;
    s16 unk226;
    s16 unk228;
    s16 unk22A;
    s16 unk22C;
    s16 unk22E;
    s16 unk230;
    s16 unk232;
    u16 unk234;
    s16 unk236;
    s16 unk238;
    s16 unk23A;
    s16 unk23C;
    s16 unk23E;
    s16 unk240;
    s16 unk242;
    s16 unk244;
    s16 unk246;
    s16 unk248;
    s16 unk24A;
    s16 unk24C;
    s16 unk24E;
    s16 unk250;
    s16 unk252;
    s16 unk254;
    s16 unk256;
    s16 unk258;
    s16 unk25A;
    s16 unk25C;
    s16 unk25E;
    s16 unk260;
    s16 unk262;
    s16 unk264;
    s16 unk266;
    s16 unk268;
    s16 unk26A;
    s16 unk26C;
    s16 unk26E;
    s16 unk270;
    s16 unk272;
    s16 unk274;
    s16 unk276;
    s16 unk278;
    s16 unk27A;
    s16 unk27C;
    s16 unk27E;
    s16 unk280;
    s16 unk282;
    u16 unk284;
    s16 unk286;
    u16 unk288;
    s16 unk28A;
    u16 unk28C;
    s16 unk28E;
    u16 unk290;
    s16 unk292;
    s16 unk294;
    s16 unk296;
    s16 unk298;
    s16 unk29A;
    s16 unk29C;
    s16 unk29E;
    s16 unk2A0;
    s16 unk2A2;
    s16 unk2A4;
    s16 unk2A6;
    s16 unk2A8;
    s16 unk2AA;
    s16 unk2AC;
    s16 unk2AE;
    s16 unk2B0;
    s16 unk2B2;
    s16 unk2B4;
    s16 unk2B6;
    s16 unk2B8;
    s16 unk2BA;
    s16 unk2BC;
    s16 unk2BE;
    s16 unk2C0;
    s16 unk2C2;
    s16 unk2C4;
    s16 unk2C6;
    s16 unk2C8;
    s16 unk2CA;
    s16 unk2CC;
    s16 unk2CE;
    s16 unk2D0;
    s16 unk2D2;
    s16 unk2D4;
    s16 unk2D6;
    s16 unk2D8;
    s16 unk2DA;
    s16 unk2DC;
    s16 unk2DE;
    s16 unk2E0;
    s16 unk2E2;
    s16 unk2E4;
    s16 unk2E6;
    s16 unk2E8;
    s16 unk2EA;
    s16 unk2EC;
    s16 unk2EE;
    s16 unk2F0;
    s16 unk2F2;
    s16 unk2F4;
    s16 unk2F6;
    s16 unk2F8;
    s16 unk2FA;
    s16 unk2FC;
    s16 unk2FE;
    s16 unk300;
    s16 unk302;
    s16 unk304;
    s16 unk306;
    s16 unk308;
    s16 unk30A;
    s16 unk30C;
    s16 unk30E;
    s16 unk310;
    s16 unk312;
    s16 unk314;
    s16 unk316;
    s16 unk318;
    s16 unk31A;
    s16 unk31C;
    s16 unk31E;
    s16 unk320;
    s16 unk322;
    s16 unk324;
    s16 unk326;
    s16 unk328;
    s16 unk32A;
    s16 unk32C;
    s16 unk32E;
    s16 unk330;
    s16 unk332;
    s32 unk334;
    s16 unk338;
    s16 unk33A;
    s16 unk33C;
    s16 unk33E;
    s16 unk340;
    s16 unk342;
    s16 unk344;
    s16 unk346;
    s16 unk348;
    s16 unk34A;
    s16 unk34C;
    s16 unk34E;
    s16 unk350;
    s16 unk352;
    s16 unk354;
    s16 unk356;
    s16 unk358;
    s16 unk35A;
    s16 unk35C;
    s16 unk35E;
    s16 unk360;
    u16 unk362;
    s16 unk364;
    s16 unk366;
    s16 unk368;
    s16 unk36A;
    s16 unk36C;
    s16 unk36E;
    s16 unk370;
    s16 unk372;
    s16 unk374;
    s16 unk376;
    s16 unk378;
    s16 unk37A;
    s16 unk37C;
    s16 unk37E;
    s16 unk380;
    s16 unk382;
    s16 unk384;
    s16 unk386;
    s16 unk388;
    s16 unk38A;
    s16 unk38C;
    s16 unk38E;
    s16 unk390;
    s16 unk392;
    s16 unk394;
    s16 unk396;
    s16 unk398;
    s16 unk39A;
    s16 unk39C;
    s16 unk39E;
    s16 unk3A0;
    s16 unk3A2;
    s16 unk3A4;
    s16 unk3A6;
    s16 unk3A8;
    s16 unk3AA;
    s16 unk3AC;
    s16 unk3AE;
    u8 *unk3B0;
    s16 unk3B4;
    s16 unk3B6;
} Obj;

extern u8 *D_800BCE80_anims;
extern u16 D_800BCE04_gameFlags;
extern s16 D_8012CCF0[];
extern s16 D_8012CD10[];
extern s16 D_8012CD12[];
extern s16 Boxing_Length3_801109D0(s16, s16, s16);
extern s32 Boxing_Hypot_80111B30(s32, s32);
extern void Boxing_PlaySE_80112038(s32);
extern void func_8011CB08(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_8011CF98(SVECTOR *, MATRIX *);

static __inline__ s16 angdiff(s32 a, s16 b) {
    s16 r;

    b -= a;
    if (b & 0x800) {
        r = b | 0xF000;
    } else {
        r = b & 0xFFF;
    }
    return r;
}

void Boxing_UpdateDowned_8010559C(Obj *o) {
    MATRIX m;
    SVECTOR v;
    SVECTOR r;
    SVECTOR pad;
    s16 n;
    s16 s;
    u8 *p;
    u8 *q;
    u8 *q2;
    s16 a;
    s16 b;
    s32 k;
    s16 d;
    s32 t;
    s32 mm;
    s32 u;
    s32 w;
    s32 u2;
    s32 w2;

    if (o->unk328 < 0x1F5) {
        r.vx = 0;
        r.vy = o->unk8;
        r.vz = 0;
        func_8011CF98(&r, &m);
        func_8011CB08(&m, (SVECTOR *)&o->unk21C, &v);
        n = 0;
        if (o->unk2 + v.vx < -0x154) {
            v.vx = -0x154 - o->unk2;
            n = 1;
        }
        if (o->unk2 + v.vx > 0x154) {
            v.vx = 0x154 - o->unk2;
            n++;
        }
        if (o->unk6 + v.vz < -0x154) {
            v.vz = -0x154 - o->unk6;
            n++;
        }
        if (o->unk6 + v.vz > 0x154) {
            v.vz = 0x154 - o->unk6;
            n++;
        }
        if (n) {
            r.vx = 0;
            r.vy = -o->unk8;
            r.vz = 0;
            func_8011CF98(&r, &m);
            func_8011CB08(&m, &v, (SVECTOR *)&o->unk21C);
        }
        s = o->unk32A >> 6;
        if (s > 0x100) {
            s = 0x100;
        }
        if (s < 0x40) {
            s = 0x40;
        }
        o->unk370 += (s - o->unk370) >> 4;
        o->unk298 = o->unk36E += o->unk370;
        if (o->unk0 & 0x10) {
            k = *(s16 *)o->unk3B0 << 7;
            o->unk3B4 += 0x73;
            if (o->unk3B4 >= k) {
                if (!(o->unk0 & 0x40)) {
                    if (o->unk3B0 == D_800BCE80_anims + ((s32 *)D_800BCE80_anims)[4] || o->unk3B0 == D_800BCE80_anims + ((s32 *)D_800BCE80_anims)[5]) {
                        o->unk3B0 = D_800BCE80_anims + ((s32 *)D_800BCE80_anims)[7];
                    } else if (o->unk3B0 == D_800BCE80_anims + ((s32 *)D_800BCE80_anims)[6]) {
                        o->unk3B0 = D_800BCE80_anims + ((s32 *)D_800BCE80_anims)[8];
                    } else {
                        o->unk3B0 = D_800BCE80_anims + ((s32 *)D_800BCE80_anims)[1];
                    }
                    o->unk3B4 = 0;
                    o->unk0 |= 0x40;
                } else {
                    if (!(o->unk0 & 0x20)) {
                        Boxing_PlaySE_80112038(0xC);
                    }
                    o->unk3B4 = k - 0x80;
                    o->unk0 |= 0x20;
                }
            }
        } else {
            if (o->unk32C < 0x4268) {
                q = D_800BCE80_anims + ((s32 *)D_800BCE80_anims)[4];
            } else {
                q = D_800BCE80_anims + ((s32 *)D_800BCE80_anims)[5];
            }
            q2 = D_800BCE80_anims + ((s32 *)D_800BCE80_anims)[6];
            a = *(u16 *)q;
            b = *(u16 *)q2;
            if (D_800BCE04_gameFlags & 0xD00) {
                {
                    s32 z = o->unk32A;
                    t = (a + b + 8) << 7;
                    if (t < z * 2) {
                        o->unk32A = t >> 1;
                    }
                }
            }
            k = o->unk32A * 2;
            if (k < (a + b + 8) << 7) {
                if (k < (b + 8) << 7) {
                    o->unk3B0 = q2;
                    if (k < 0x400) {
                        o->unk3B4 = (b << 7) - 1;
                    } else {
                        o->unk3B4 = ((b + 8) << 7) - (s16)(k + 1);
                    }
                } else {
                    o->unk3B0 = q;
                    o->unk3B4 = ((a + b + 8) << 7) - (s16)(k + 1);
                }
            } else {
                p = D_800BCE80_anims + ((s32 *)D_800BCE80_anims)[2];
                o->unk3B0 = p;
                k = o->unk334 + (o->unk334 >> 1);
                k %= *(s16 *)p << 7;
                o->unk3B4 = k;
            }
        }
    } else {
        o->unk3B0 = D_800BCE80_anims + ((s32 *)D_800BCE80_anims)[1];
        s = o->unk32A >> 6;
        if (s > 0x100) {
            s = 0x100;
        }
        if (s < 0x40) {
            s = 0x40;
        }
        o->unk370 += (s - o->unk370) >> 4;
        o->unk298 = o->unk36E += o->unk370;
        o->unk214 -= o->unk214 >> 4;
        o->unk216 += angdiff(o->unk216, o->unk362) >> 4;
        o->unk33A -= o->unk33A / 32;
        o->unk33E -= o->unk33E / 32;
        o->unk33C += 0x14;
        o->unk21C += o->unk33A / 16;
        o->unk220 += o->unk33E / 16;
        o->unk21E += o->unk33C / 16;
        if (o->unk21E > 0) {
            o->unk33C = -(o->unk33C >> 1) + 4;
            if (o->unk33C > 0) {
                o->unk33C = 0;
            }
            o->unk33E = 0;
            o->unk33A = 0;
            o->unk21E = 0;
        }
        o->unk364 += 0x20;
        o->unk224 += (0x60 - o->unk224) >> 4;
        o->unk22C += (-0x60 - o->unk22C) >> 4;
        o->unk228 += (0x80 - o->unk228) >> 4;
        o->unk230 += (0x80 - o->unk230) >> 4;
        o->unk226 -= (o->unk364 - o->unk33C * 2) / 16;
        o->unk22E -= (o->unk364 - o->unk33C * 2) / 16;
        if (o->unk226 + o->unk22E < -0x1F) {
            o->unk364 = -(o->unk364 >> 1) + 4;
            if (o->unk364 > 0) {
                o->unk364 = 0;
            }
        }
        if (o->unk226 < -0x10) {
            o->unk226 = -0x10;
        }
        if (o->unk22E < -0x10) {
            o->unk22E = -0x10;
        }
        s = o->unk364 + (D_8012CD10[0] - (o->unk36 >> 4));
        if (s < o->unk21E * 16) {
            s = o->unk21E * 16;
        }
        o->unk234 = angdiff(o->unk234, s) >> 3;
        o->unk236 = D_8012CD12[0] + (o->unk34 >> 4);
        o->unk368 -= o->unk368 >> 5;
        o->unk238 = angdiff(0, o->unk368) >> 4;
        s = (s < 0) ? -s : s;
        if (s > 0x80) {
            s = 0x80;
        }
        mm = o->unk36 * s;
        o->unk23C = D_8012CCF0[0x10] + o->unk34;
        o->unk23E = D_8012CCF0[0x11] + mm / 128;
        o->unk240 = D_8012CCF0[0x12] + (o->unk38 >> 3) - (Boxing_Hypot_80111B30(o->unk34, o->unk36) >> 3);
        o->unk354 += 0x10;
        o->unk35C += 0x10;
        o->unk352 -= o->unk352 / 16;
        o->unk35A -= o->unk35A / 16;
        o->unk356 -= o->unk356 / 16;
        o->unk35E -= o->unk35E / 16;
        o->unk254 += o->unk352 / 16;
        o->unk256 += o->unk356 / 16;
        o->unk25C += o->unk35A / 16;
        o->unk25E += o->unk35E / 16;
        o->unk258 -= (o->unk354 - o->unk364 / 2) / 16;
        o->unk260 -= (o->unk35C - o->unk364 / 2) / 16;
        if (o->unk258 < o->unk21E - 0x10) {
            o->unk258 = o->unk21E - 0x10;
            o->unk354 = -(o->unk354 >> 1) + 4;
            if (o->unk354 > 0) {
                o->unk354 = 0;
            }
        }
        if (o->unk260 < o->unk21E - 0x10) {
            o->unk260 = o->unk21E - 0x10;
            o->unk35C = -(o->unk35C >> 1) + 4;
            if (o->unk35C > 0) {
                o->unk35C = 0;
            }
        }
        d = Boxing_Length3_801109D0(o->unk254, o->unk256, o->unk258);
        if (d > 0x80) {
            o->unk254 = (o->unk254 << 7) / d;
            o->unk256 = (o->unk256 << 7) / d;
            o->unk258 = (o->unk258 << 7) / d;
        }
        d = Boxing_Length3_801109D0(o->unk25C, o->unk25E, o->unk260);
        if (d > 0x80) {
            o->unk25C = (o->unk25C << 7) / d;
            o->unk25E = (o->unk25E << 7) / d;
            o->unk260 = (o->unk260 << 7) / d;
        }
        o->unk344 += 0x10;
        o->unk34C += 0x10;
        o->unk342 -= o->unk342 / 16;
        o->unk346 -= o->unk346 / 16;
        o->unk34A -= o->unk34A / 16;
        o->unk34E -= o->unk34E / 16;
        o->unk278 -= (o->unk344 - o->unk33C) / 16;
        o->unk280 -= (o->unk34C - o->unk33C) / 16;
        u = o->unk342 / 16;
        w = o->unk346 / 16;
        o->unk274 -= u;
        o->unk264 -= u;
        o->unk276 -= w;
        o->unk266 -= w;
        u2 = o->unk34A / 16;
        w2 = o->unk34E / 16;
        o->unk27C -= u2;
        o->unk26C -= u2;
        o->unk27E -= w2;
        o->unk26E -= w2;
        if (o->unk21E - o->unk278 > 0) {
            o->unk344 = -(o->unk344 >> 1) + 4;
            if (o->unk344 > 0) {
                o->unk344 = 0;
            }
            o->unk346 = 0;
            o->unk342 = 0;
            o->unk278 = o->unk21E;
        }
        if (o->unk21E - o->unk280 > 0) {
            o->unk34C = -(o->unk34C >> 1) + 4;
            if (o->unk34C > 0) {
                o->unk34C = 0;
            }
            o->unk34E = 0;
            o->unk34A = 0;
            o->unk280 = o->unk21E;
        }
        o->unk268 = o->unk278 + 0x20;
        o->unk266 = o->unk276;
        o->unk270 = o->unk280 + 0x20;
        o->unk26E = o->unk27E;
        d = Boxing_Length3_801109D0(o->unk274, o->unk276, o->unk278);
        if (d > 0x80) {
            o->unk274 = (o->unk274 << 7) / d;
            o->unk276 = (o->unk276 << 7) / d;
            o->unk278 = (o->unk278 << 7) / d;
            o->unk264 = (o->unk264 << 7) / d;
            o->unk266 = (o->unk266 << 7) / d;
            o->unk268 = (o->unk268 << 7) / d;
        }
        d = Boxing_Length3_801109D0(o->unk27C, o->unk27E, o->unk280);
        if (d > 0x80) {
            o->unk27C = (o->unk27C << 7) / d;
            o->unk27E = (o->unk27E << 7) / d;
            o->unk280 = (o->unk280 << 7) / d;
            o->unk26C = (o->unk26C << 7) / d;
            o->unk26E = (o->unk26E << 7) / d;
            o->unk270 = (o->unk270 << 7) / d;
        }
        o->unk284 += angdiff(o->unk284, -0x100) >> 3;
        o->unk28C += angdiff(o->unk28C, -0x100) >> 3;
        o->unk288 += angdiff(o->unk288, -0x100) >> 3;
        o->unk290 += angdiff(o->unk290, 0x100) >> 3;
    }
}
