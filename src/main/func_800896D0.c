#include "ctx.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct Thing {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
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
} Thing;

typedef struct Node {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 pad18[4];
    s32 unk1C;
} Node;

typedef struct {
    u8 pad[0x8214];
    Thing *unk8214;
} Unk800EC410;

extern Unk800EC410 D_800EC410;
extern Node *D_800B4E24;
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void func_8008AB4C(Thing *, Vec3s16 *, s16);
extern void func_8008AC90(Thing *, Vec3s16 *, s16);
extern s32 func_8008B140(Thing *);
extern void func_8002FCE0(SVECTOR *, s32);
extern s16 func_80088ACC(Thing *);
extern void func_8008B308(Thing *);

s32 func_800896D0(Thing *a, s16 id) {
    SVECTOR sp10;
    Vec3s16 sp18;
    s16 type;
    s16 kind;
    s16 cx, cy, cz;
    s16 nx, ny, nz;
    s32 ang;
    s32 ang2;
    s16 c;
    s32 d;

    type = a->unk12 & 0xFF;
    kind = a->unk12 & 0xF00;
    if (a->unk22 < 0) {
        cx = a->unk0;
        cy = a->unk2;
        cz = a->unk4;
    } else {
        cx = D_800EC410.unk8214[a->unk22].unk0;
        cy = D_800EC410.unk8214[a->unk22].unk2;
        cz = D_800EC410.unk8214[a->unk22].unk4;
    }
    ang = (a->unkC << 12) / a->unk1C;
    if (type == 5) {
        ang2 = (a->unk32 << 12) / a->unk34;
    }
    if (kind == 0x100) {
        nx = cx + a->unk1A * func_8002FB70(ang) / 4096;
        if (type == 5) {
            d = func_8002FB70(ang2) / 32 - 0x80;
            ny = cy + d;
        } else {
            ny = cy;
        }
        nz = cz + a->unk1A * func_8002FC40(ang) / 4096;
    } else if (kind == 0x200) {
        nx = cx;
        ny = cy + a->unk1A * func_8002FC40(ang) / 4096;
        nz = cz + a->unk1A * func_8002FB70(ang) / 4096;
    } else {
        nx = cx + a->unk1A * func_8002FC40(ang) / 4096;
        ny = cy + a->unk1A * func_8002FB70(ang) / 4096;
        nz = cz;
    }
    sp18.x = nx - a->unk0;
    sp18.y = ny - a->unk2;
    sp18.z = nz - a->unk4;
    func_8008AB4C(a, &sp18, id);
    sp18.x = nx;
    sp18.y = ny;
    sp18.z = nz;
    func_8008AC90(a, &sp18, id);
    if (a->unkE >= 0) {
        if (kind == 0x100) {
            D_800B4E24[a->unkE].unk10 = nx;
            D_800B4E24[a->unkE].unk14 = nz;
        } else if (kind == 0x200) {
            D_800B4E24[a->unkE].unk12 = ny;
            D_800B4E24[a->unkE].unk14 = nz;
        } else {
            D_800B4E24[a->unkE].unk10 = nx;
            D_800B4E24[a->unkE].unk12 = ny;
        }
        if (type == 4) {
            D_800B4E24[a->unkE].unk12 -= a->unk8;
        }
        if (func_8008B140(a) == 0 && kind == 0x100 && type == 3) {
            sp10.vx = 0;
            sp10.vy = ang;
            sp10.vz = 0;
            func_8002FCE0(&sp10, D_800B4E24[a->unkE].unk1C);
        }
    }
    if (kind == 0x100) {
        a->unk0 = nx;
        a->unk4 = nz;
    } else if (kind == 0x200) {
        a->unk2 = ny;
        a->unk4 = nz;
    } else {
        a->unk0 = nx;
        a->unk2 = ny;
    }
    a->unk20 = func_80088ACC(a);
    func_8008B308(a);
    if ((a->unk12 & 0xF000) == 0) {
        c = a->unkC + 1;
        a->unkC = c;
        if (a->unk1C < c) {
            a->unkC = c - a->unk1C;
        }
        if (type == 5) {
            c = a->unk32 + 1;
            a->unk32 = c;
            if (a->unk34 < c) {
                a->unk32 = c - a->unk34;
            }
        }
    } else {
        c = a->unkC - 1;
        a->unkC = c;
        if (c < 0) {
            a->unkC = c + a->unk1C;
        }
        if (type == 5) {
            c = a->unk32 - 1;
            a->unk32 = c;
            if (c < 0) {
                a->unk32 = c + a->unk34;
            }
        }
    }
    return 0;
}
