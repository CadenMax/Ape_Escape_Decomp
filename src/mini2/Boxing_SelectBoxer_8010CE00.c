#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Rct;

typedef struct {
    Rct clip;
    s16 ofs[2];
    u8 pad[0x5C - 0xC];
} DrawEnv;

typedef struct {
    u8 pad[0x40];
} Blk40;

extern s16 D_800BCE14;
extern u8 *D_800BCE4C;
extern s16 D_800BCE94;
extern s16 D_800BCE16;
extern s16 D_800BCDFC;
extern s32 D_800BCE1C;
extern s32 D_800BCE30;
extern s32 D_800BCE34;
extern s16 D_800BCEBE;
extern s16 D_800BCEC8;
extern u8 *D_800BCE8C;
extern u8 *D_800BCE24;
extern s32 D_800BCEA0;
extern s32 D_800BCEA4;

extern s16 D_80135E78[];
extern s16 D_80135E50[];
extern s32 D_8014B7A0[];
extern u8 D_8015DBA0[][0x2A00];
extern u8 D_801473D0[];
extern MATRIX D_801360E0;
extern s16 D_8012CF24[];
extern s16 D_8012CF48[];
extern s16 D_8012CF70[];
extern u8 *D_8012F044[];
extern u8 D_8012F110[];
extern u8 D_8012F128[];
extern DrawEnv D_8016A4D0[];
extern Blk40 D_8016A3E8[];

extern void Boxing_Decompress_801116E0(void *, void *);
extern void Boxing_ClearOTs_80117EC4(void);
extern void Boxing_ClearScreen_801119F4(void);
extern void func_8011964C(s32);
extern void func_801196E4(s32);
extern void func_801209D8(s32);
extern void Boxing_BeginFrame_801135E8(s32);
extern void func_80119B08(void *, s32);
extern void Boxing_PlayBgm_8011187C(s32);
extern void Boxing_FadeOutBgm_801121B4(s32);
extern void Boxing_DrawSprite_80101F00(u8 *, s32, s32, s32);
extern void Boxing_DrawBackdrop_8010CCCC(void);
extern void Boxing_PlaySE_80112038(s32);
extern void func_8011CF98(SVECTOR *, MATRIX *);
extern void Boxing_DrawModel_80104818(u8 *, MATRIX *, u8 *, s32);
extern void Boxing_PrintText_80104BA4(void *);
extern void Boxing_GetTextRect_80104CB4(void *, Rct *);
extern void Boxing_DrawFrame_80114F98(Rct *, u8 *, s32);
extern void Boxing_DrawArrows_80115334(Rct *, u8 *, s32);
extern void func_8011C408(u8 *, u8 *, u8 *);
extern void func_8011A470(u8 *, Rct *);
extern void func_8011C3C8(u8 *, void *);
extern int abs(int);

s16 Boxing_SelectBoxer_8010CE00(s16 id, s16 arg1, u16 flags) {
    u8 *bufs[4];
    SVECTOR rot;
    Rct r;
    s16 sel;
    s16 base;
    s16 dir;
    s16 i;
    s32 j;
    s32 m;
    s32 pad;
    s16 d;
    s16 ofs;
    s16 k;
    u8 *name;
    s32 c;
    s16 s;
    s16 lo;

    for (sel = 0; sel < D_800BCE14; sel++) {
        if (D_80135E78[sel] == id) {
            break;
        }
    }
    if (sel >= D_800BCE14) {
        sel = 0;
    }
    base = 0;
    dir = 0;
    for (i = 0; i < 4; i++) {
        bufs[i] = D_8015DBA0[i];
        d = D_80135E78[(sel + D_800BCE14 + (m = i - 1)) % D_800BCE14];
        Boxing_Decompress_801116E0(D_8014B7A0 + D_8014B7A0[d] / 4, bufs[(base + i) & 3]);
    }
    Boxing_ClearOTs_80117EC4();
    D_800BCE94 = 0;
    D_800BCE4C = D_801473D0;
    D_800BCE16 = 0;
    D_800BCDFC = 0;
    Boxing_ClearScreen_801119F4();
    func_8011964C(1);
    D_800BCE1C = -1;
    D_800BCE34 = -1;
    D_800BCE30 = -1;
    func_801196E4(0);
    func_801209D8(0);
    do {
        Boxing_BeginFrame_801135E8(1);
        func_80119B08(D_800BCE8C, 0x400);
        if (D_800BCEBE != 1 || D_800BCEC8 == 0) {
            if (D_800BCEBE < 0 || D_800BCEC8 == 0) {
                Boxing_PlayBgm_8011187C(1);
            } else {
                Boxing_FadeOutBgm_801121B4(0x32);
            }
        }
        Boxing_DrawSprite_80101F00(D_800BCE4C + 0x34, 8, 0xC, 0x17);
        pad = 0;
        Boxing_DrawBackdrop_8010CCCC();
        D_800BCDFC++;
        D_800BCE16++;
        if (flags & 1) {
            pad = D_800BCEA0;
        }
        if (flags & 2) {
            pad |= D_800BCEA4;
        }
        if (dir != 0) {
            if (dir >= 0) {
                if (++dir >= 0x10) {
                    sel = (sel + D_800BCE14 - 1) % D_800BCE14;
                    base--;
                    dir = 0;
                }
            } else {
                if (--dir < -0xF) {
                    sel = (sel + D_800BCE14 + 1) % D_800BCE14;
                    base++;
                    dir = 0;
                }
            }
        }
        if (dir == 0 || abs(dir) >= 4) {
            if (pad & 0x8000) {
                d = 1;
            } else {
                d = 0;
            }
            if (pad & 0x2000) {
                d = -1;
            }
            if (d != 0) {
                if (dir != 0) {
                    if (dir >= 0) {
                        sel = (sel + D_800BCE14 - 1) % D_800BCE14;
                        base--;
                    } else {
                        sel = (sel + D_800BCE14 + 1) % D_800BCE14;
                        base++;
                    }
                }
                dir = d;
                if (dir != 0) {
                    Boxing_PlaySE_80112038(1);
                }
            }
        }
        rot.vy = 0x180;
        rot.vx = 0;
        rot.vz = 0;
        D_801360E0.t[1] = 0x4E;
        D_801360E0.t[2] = 0xAF0;
        D_801360E0.t[0] = 0;
        if (dir >= 0) {
            d = D_8012CF24[dir];
        } else {
            d = -D_8012CF24[-dir];
        }
        ofs = d;
        D_801360E0.t[0] = ofs - 0x80;
        rot.vy = 0x180 - D_801360E0.t[0] * 16;
        func_8011CF98(&rot, &D_801360E0);
        Boxing_DrawModel_80104818(bufs[base & 3], &D_801360E0, D_800BCE8C, 0);
        D_801360E0.t[0] = ofs;
        rot.vy = 0x180 - ofs * 16;
        func_8011CF98(&rot, &D_801360E0);
        Boxing_DrawModel_80104818(bufs[(base + 1) & 3], &D_801360E0, D_800BCE8C, 0);
        D_801360E0.t[0] = ofs + 0x80;
        rot.vy = 0x180 - D_801360E0.t[0] * 16;
        func_8011CF98(&rot, &D_801360E0);
        Boxing_DrawModel_80104818(bufs[(base + 2) & 3], &D_801360E0, D_800BCE8C, 0);
        if (abs(dir) >= 4) {
            if (dir >= 0) {
                D_801360E0.t[0] = ofs - 0x100;
            } else {
                D_801360E0.t[0] = ofs + 0x100;
            }
            rot.vy = 0x180 - D_801360E0.t[0] * 16;
            func_8011CF98(&rot, &D_801360E0);
            Boxing_DrawModel_80104818(bufs[(base + 3) & 3], &D_801360E0, D_800BCE8C, 0);
        } else if (abs(dir) == 2) {
            if (dir >= 0) {
                d = D_80135E78[(sel + D_800BCE14 - 2) % D_800BCE14];
            } else {
                d = D_80135E78[(sel + D_800BCE14 + 2) % D_800BCE14];
            }
            j = d;
            Boxing_Decompress_801116E0(D_8014B7A0 + D_8014B7A0[j] / 4, bufs[(base + 3) & 3]);
        }
        d = sel;
        if (dir != 0) {
            if (dir >= 0) {
                d = (sel + D_800BCE14 - 1) % D_800BCE14;
            } else {
                d = (sel + D_800BCE14 + 1) % D_800BCE14;
            }
        }
        name = D_8012F044[D_80135E78[d]];
        for (i = 0; i < 0xF; i++) {
            D_8012CF48[i + 3] = c = name[i];
            if (c == 0) {
                break;
            }
        }
        D_8012CF48[i + 3] = -1;
        if (flags & 8) {
            Boxing_PrintText_80104BA4(arg1 ? D_8012F128 : D_8012F110);
        }
        Boxing_PrintText_80104BA4(D_8012CF48);
        Boxing_GetTextRect_80104CB4(D_8012CF48, &r);
        Boxing_DrawFrame_80114F98(&r, D_800BCE4C + 0x34, 0xF);
        if (D_800BCDFC & 8) {
            Boxing_DrawArrows_80115334(&r, D_800BCE4C + 0x34, 3);
        }
        if ((D_800BCE30 & 0xC) && (flags & 4)) {
            s = D_80135E50[sel];
            if (s < 0x300) {
                D_8012CF70[4] = (s >> 8) + 0x31;
                lo = (u8)D_80135E50[sel];
                D_8012CF70[6] = lo / 10 + 0x30;
                D_8012CF70[7] = lo % 10 + 0x30;
                Boxing_PrintText_80104BA4(D_8012CF70);
            }
        }
        func_8011C408(D_800BCE4C + 0x10, D_800BCE8C, D_800BCE8C + 0xFFC);
        r = D_8016A4D0[D_800BCE94].clip;
        r.x = 0x20;
        r.w = 0x100;
        func_8011A470(D_800BCE24, &r);
        func_8011C3C8(D_800BCE4C + 0x10, D_800BCE24);
        D_800BCE24 += 0xC;
        func_8011C3C8(D_800BCE4C + 0x14, &D_8016A3E8[D_800BCE94]);
    } while (!(pad & 0x860));
    func_801196E4(0);
    func_801209D8(0);
    if (dir != 0) {
        if (dir >= 0) {
            sel = (sel + D_800BCE14 - 1) % D_800BCE14;
        } else {
            sel = (sel + D_800BCE14 + 1) % D_800BCE14;
        }
    }
    Boxing_PlaySE_80112038(0);
    return D_80135E78[sel];
}
