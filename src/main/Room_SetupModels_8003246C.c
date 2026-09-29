#include "ctx.h"

typedef struct {
    u16 w;
    u16 h;
    s32 n;
    u32 data[1];
} MapHdr;

typedef struct {
    u16 w;
    u16 h;
    s32 n;
    u32 *p8;
    u32 *pC;
    u32 *p10;
    u32 *p14;
} Map;

typedef struct {
    u16 model;
    u16 unk2;
    u16 x;
    u16 y;
    u16 z;
    u16 padA;
} Inst;

typedef struct {
    u8 pad0[4];
    u16 unk4;
} UnkEntry;

typedef struct {
    u32 *unk0;
    u8 pad4[0xC];
    s16 x;
    s16 y;
    s16 z;
    u16 unk16;
    u8 pad18[4];
    s32 unk1C;
} Obj;

typedef struct {
    u8 pad0[0x819C];
    u32 *unk819C;
    MapHdr *unk81A0;
    u8 pad81A4[0x822C - 0x81A4];
    u8 *unk822C;
    Inst *unk8230;
    u8 pad8234[0x8288 - 0x8234];
    s32 unk8288;
} D_800EC410_t;

extern D_800EC410_t D_800EC410;
extern Map D_800EC060;
extern Obj *D_800B4E24;
extern MATRIX D_800E79C0[];
extern u8 D_800A49C0[];

extern Obj *func_8008C298(s32);
extern void func_80015C54(Obj *, void *);
extern s16 func_8004628C(s16, s16, s16, s32);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_800308B0(s32, MATRIX *);
extern void func_800A3800(u8 *);
extern void func_800A37E0(s32);

// Room_Enter step: sets up the room's placed models (list D_800EC410+0x8230,
// count +0x8288) into D_800B4E24; too many prints "RT Model Over!!".
s32 Room_SetupModels_8003246C(void) {
    s32 i;
    s32 cnt;
    MATRIX *mp;
    Obj *o;
    s32 x, y, z;

    D_800EC060.w = D_800EC410.unk81A0->w;
    D_800EC060.h = D_800EC410.unk81A0->h;
    if (!(*D_800EC410.unk819C & 2)) {
        D_800EC060.n = D_800EC410.unk81A0->n;
        D_800EC060.p8 = D_800EC410.unk81A0->data;
        D_800EC060.pC = &D_800EC410.unk81A0->data[D_800EC060.w * D_800EC060.h];
        D_800EC060.p10 = &D_800EC410.unk81A0->data[D_800EC060.w * D_800EC060.h] + D_800EC060.n;
        D_800EC060.p14 = D_800EC060.p10 + D_800EC060.w * D_800EC060.h * 2;
    }
    D_800B4E24 = (o = func_8008C298(D_800EC410.unk8288 << 5));
    for (i = cnt = 0; i < D_800EC410.unk8288; i++) {
        func_80015C54(&D_800B4E24[i], D_800EC410.unk822C + ((UnkEntry *)(D_800EC410.unk822C + D_800EC410.unk8230[i].model * 4))->unk4 * 4);
        x = D_800B4E24[i].x = D_800EC410.unk8230[i].x;
        y = D_800B4E24[i].y = D_800EC410.unk8230[i].y;
        z = D_800B4E24[i].z = D_800EC410.unk8230[i].z;
        switch (*D_800B4E24[i].unk0 & 0xFF) {
        case 4:
        case 5:
            D_800B4E24[i].unk16 = -1;
            break;
        default:
            D_800B4E24[i].unk16 = func_8004628C(x, y, z, 0);
            break;
        }
        if ((*D_800B4E24[i].unk0 & 0xF) != 3) {
            D_800B4E24[i].unk1C = D_800EC410.unk8230[i].unk2;
        } else {
            D_800B4E24[i].unk1C = (s32)&D_800E79C0[cnt];
            Matrix_Identity_8004639C(&D_800E79C0[cnt]);
            func_800308B0(D_800EC410.unk8230[i].unk2, &D_800E79C0[cnt]);
            if (++cnt > 0x20) {
                func_800A3800(D_800A49C0);
                func_800A37E0(1);
            }
        }
        *D_800B4E24[i].unk0 &= 0xFFFF1FFF;
    }
    return 0;
}
