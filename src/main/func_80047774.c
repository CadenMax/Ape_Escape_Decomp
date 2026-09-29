#include "ctx.h"

typedef struct {
    s16 unk0;
    u16 unk2;
    u8 unk4[0xC];
    s32 key[8];
} Entry;

typedef struct {
    u16 unk0;
    u8 pad2[6];
    s32 key[8];
} ListEnt;

typedef struct {
    u16 magic;
    u8 unk2;
    u8 pad3;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
} Hdr;

typedef struct {
    u16 count;
    u16 unk2;
    u8 pad4[8];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 padF;
    SVECTOR delta;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 pad1C[0x2C - 0x1C];
    s16 unk2C;
    u8 unk2E;
    u8 unk2F;
    s16 unk30;
    u8 unk32;
    u8 unk33;
    u8 pad34[4];
    u8 unk38;
    u8 pad39[5];
    u8 unk3E;
    u8 unk3F;
    u8 unk40;
    u8 unk41;
    u8 unk42;
    u8 unk43;
    u8 unk44;
    u8 pad45[7];
    Entry *entries;
    s32 unk50;
    u16 *unk54;
    s32 unk58;
    ListEnt *unk5C;
    u8 *unk60;
    u8 *unk64;
    u16 unk68;
    u16 unk6A;
    u8 pad6C[0x10];
} Unk800E6990;

typedef struct {
    u8 pad[0x8258];
    u8 *unk8258;
    s32 unk825C;
    SVECTOR unk8260;
} UnkEC410;

extern Unk800E6990 D_800E6990_cameraCtl;
extern UnkEC410 D_800EC410;
extern Hdr D_800AF200;
extern u8 *D_800B4E00_cameras;
extern s32 D_800B4E04;
extern s32 D_800A4DA0;
extern SVECTOR D_800F4670_cameraEye[2];
extern u8 D_800E7980_viewMatrix[];
extern u8 D_800EC3F0[];

extern void func_80046DA0(s32);
extern void func_8004B530(void);
extern void func_800A3800(s32 *, s32 *);
extern u8 *func_8008C298(s32);
extern s32 func_80047204(s32, void *);
extern void func_8004BAF8(s32, s32, s32, s32);
extern void func_80046DCC(s32);
extern void Camera_LookAt_80046690(SVECTOR *, SVECTOR *, void *, void *, s32);
extern void Camera_StopShake_80048A0C(void);
extern void func_8004D110(void);

void func_80047774(void) {
    SVECTOR sv;
    u8 *q;
    SVECTOR *d;
    s32 k;
    s32 off;
    s32 j;
    Hdr *hdr;
    u8 *base;
    u16 *cnt;
    ListEnt *list;
    ListEnt *l;
    Entry *e;
    Entry *ent;
    Entry *e2;
    u16 f;
    s32 *ek;
    s32 *lk;
    s32 r;

    q = (u8 *)&D_800E6990_cameraCtl;
    for (k = 0; k < sizeof(D_800E6990_cameraCtl); k++) {
        *q++ = 0;
    }
    d = &D_800E6990_cameraCtl.delta;
    d->vx = 0;
    d->vy = 0;
    d->vz = 0;
    D_800E6990_cameraCtl.count = 0;
    D_800E6990_cameraCtl.unk1B = 0xFF;
    D_800E6990_cameraCtl.unkD = 0xFF;
    D_800E6990_cameraCtl.unk43 = 0;
    D_800E6990_cameraCtl.unk44 = 0;
    D_800E6990_cameraCtl.unk32 = 0;
    D_800E6990_cameraCtl.unk33 = 0;
    D_800E6990_cameraCtl.unk3E = 0;
    D_800E6990_cameraCtl.unk41 = 0;
    D_800E6990_cameraCtl.unk42 = 0;
    D_800E6990_cameraCtl.unk3F = 0;
    D_800E6990_cameraCtl.unk40 = 0;
    D_800E6990_cameraCtl.unk2F = 0;
    D_800E6990_cameraCtl.unk38 = 0;
    D_800E6990_cameraCtl.unkC = 0;
    D_800E6990_cameraCtl.unk2C = 0x148;
    func_80046DA0(0x148);
    D_800E6990_cameraCtl.unk30 = 0;
    D_800E6990_cameraCtl.unk2E = 0;
    func_8004B530();
    hdr = (Hdr *)D_800EC410.unk8258;
    D_800E6990_cameraCtl.unk50 = D_800EC410.unk825C;
    base = (u8 *)hdr;
    D_800E6990_cameraCtl.unk58 = D_800EC410.unk825C + 8;
    if (hdr != (Hdr *)0x80154000 && hdr->magic == 0x4143 && hdr->unk2 == 0x4D) {
        *(u8 *)hdr = 0x78;
    } else {
        hdr = &D_800AF200;
    }
    /* Keep the count load before the entries store and publish the count last.
     * The scopes preserve GCC 2.8.1's register weights and scheduling boundaries. */
    D_800E6990_cameraCtl.count = ({
        u16 count = hdr->unk4;
        Entry *entries = (Entry *)(base + 0x10);
        do {
            do {
                do {
                    do {
                        do {
                            do {
                                do {
                                    D_800E6990_cameraCtl.entries = entries;
                                } while (0);
                            } while (0);
                        } while (0);
                    } while (0);
                } while (0);
            } while (0);
        } while (0);
        count;
    });
    D_800E6990_cameraCtl.unk54 = (u16 *)(base + hdr->unkE);
    D_800E6990_cameraCtl.unk5C = (ListEnt *)(D_800E6990_cameraCtl.unk54 + 4);
    D_800E6990_cameraCtl.unk68 = hdr->unk8;
    D_800E6990_cameraCtl.unk60 = D_800EC410.unk8258 + hdr->unkC;
    D_800E6990_cameraCtl.unk6A = hdr->unk6;
    D_800E6990_cameraCtl.unk64 = D_800EC410.unk8258 + hdr->unkA;
    ent = D_800E6990_cameraCtl.entries;
    cnt = D_800E6990_cameraCtl.unk54;
    list = D_800E6990_cameraCtl.unk5C;
    for (k = 0; k < D_800E6990_cameraCtl.count; k++) {
        j = 0;
        ek = ent[k].key;
        off = k;
        r = k;
        if (*cnt != 0) {
            e = &ent[k];
            l = list;
        loop:
            do { lk = l->key; } while (0);
            if (ek[0] != lk[0] || ek[1] != lk[1] || ek[2] != lk[2] || ek[3] != lk[3] ||
                ek[4] != lk[4] || ek[5] != lk[5] || ek[6] != lk[6] || ek[7] != lk[7]) {
                do { do { if (j == *cnt - 1) { do { func_800A3800(&D_800A4DA0, ek); } while (0); } } while (0); } while (0);
            } else {
                do { do { e->unk0 = j; e->unk2 = l->unk0; } while (0); } while (0);
                continue;
            }
            l++;
            j++;
            if (j < *cnt) {
                goto loop;
            }
        }
    }
    D_800E6990_cameraCtl.unk2 = 0;
    D_800B4E00_cameras = func_8008C298(0x840);
    for (k = 0; k < 12; k++) {
        D_800B4E00_cameras[k * 0xB0] = 0;
    }
    sv = D_800EC410.unk8260;
    e2 = D_800E6990_cameraCtl.entries;
    D_800E6990_cameraCtl.unk18 = func_80047204(1, &sv);
    D_800E6990_cameraCtl.unk19 = func_80047204(2, &sv);
    D_800E6990_cameraCtl.unk1A = func_80047204(3, &sv);
    for (k = 0; k < D_800E6990_cameraCtl.count; k++) {
        f = e2[k].unk2;
        e2[k].unk2 = f & 0xFFF0;
        if ((f & 0x6000) == 0x2000) {
            r = func_80047204(5, e2[k].unk4);
            off = r & 0xF;
            e2[k].unk2 = (e2[k].unk2 & 0xFFF0) | off;
            func_8004BAF8(r, e2[k].unk0, (e2[k].unk2 >> 13) & 3, 1);
        }
    }
    D_800E6990_cameraCtl.unkE = D_800E6990_cameraCtl.unk18;
    func_80046DCC(D_800E6990_cameraCtl.unk18);
    Camera_LookAt_80046690(&D_800F4670_cameraEye[0], &D_800F4670_cameraEye[1], D_800E7980_viewMatrix, D_800EC3F0, 0);
    D_800B4E04 = 0;
    Camera_StopShake_80048A0C();
    func_8004D110();
}
