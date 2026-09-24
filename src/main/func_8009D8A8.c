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

extern StructF5B80 D_800F5B80[];
extern E1240 D_800E1240[];
extern Hdr *D_800F7688[];
extern Hdr *D_800E1930;
extern s32 D_800E1914[];
extern u8 *D_800E1924[];
extern u8 *D_800E1928[];
extern u8 *D_800E1920[];
extern u8 *D_800E1918[];
extern u8 *D_800E191C[];
Hdr *func_8009D8A8(u32 arg0) {
    StructF5B80 *p;
    E1240 *e;
    Hdr *h;
    s32 *q;

    p = D_800F5B80;
    p += arg0 & 0xFF;
    e = D_800E1240;
    h = e[p->unk20].unk4;
    D_800F7688[0] = h;
    D_800E1930 = h;
    D_800E1914[0] = p->unk10;
    D_800E1928[0] = D_800E1924[0] = (u8 *)h + h->e[0].c;
    q = &h->e[p->unk27].a;
    D_800E1920[0] = (u8 *)h + h->e[0].b;
    D_800E191C[0] = D_800E1918[0] = (u8 *)h + *q;
    return h;
}
