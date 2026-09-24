#include "ctx.h"

typedef struct Ent { s32 a, b, c, d; } Ent;
typedef struct Hdr { s32 h[4]; Ent e[1]; } Hdr;
typedef struct E1240 { s32 unk0; Hdr *unk4; s32 unk8; } E1240;
typedef struct StructF5B80 {
    u8 pad0[0x10];
    s32 unk10;
    u8 pad14[0xC];
    u8 unk20;
    u8 pad21[6];
    u8 unk27;
    u8 pad28[0xF8];
} StructF5B80;

extern StructF5B80 D_8017EBB8[];
extern E1240 D_8017E4C0[];
extern Hdr *D_801806C8[];
extern Hdr *D_8017EBB0;
extern s32 D_8017EB94[];
extern u8 *D_8017EBA4[];
extern u8 *D_8017EBA8[];
extern u8 *D_8017EBA0[];
extern u8 *D_8017EB98[];
extern u8 *D_8017EB9C[];
Hdr *func_8012EFDC(u32 arg0) {
    StructF5B80 *p;
    E1240 *e;
    Hdr *h;
    s32 *q;

    p = D_8017EBB8;
    p += arg0 & 0xFF;
    e = D_8017E4C0;
    h = e[p->unk20].unk4;
    D_801806C8[0] = h;
    D_8017EBB0 = h;
    D_8017EB94[0] = p->unk10;
    D_8017EBA8[0] = D_8017EBA4[0] = (u8 *)h + h->e[0].c;
    q = &h->e[p->unk27].a;
    D_8017EBA0[0] = (u8 *)h + h->e[0].b;
    D_8017EB9C[0] = D_8017EB98[0] = (u8 *)h + *q;
    return h;
}
