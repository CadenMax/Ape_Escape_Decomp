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

extern StructF5B80 D_8016F3F8[];
extern E1240 D_8016ED00[];
extern Hdr *D_80170F08[];
extern Hdr *D_8016F3F0;
extern s32 D_8016F3D4[];
extern u8 *D_8016F3E4[];
extern u8 *D_8016F3E8[];
extern u8 *D_8016F3E0[];
extern u8 *D_8016F3D8[];
extern u8 *D_8016F3DC[];
Hdr *func_801234BC(u32 arg0) {
    StructF5B80 *p;
    E1240 *e;
    Hdr *h;
    s32 *q;

    p = D_8016F3F8;
    p += arg0 & 0xFF;
    e = D_8016ED00;
    h = e[p->unk20].unk4;
    D_80170F08[0] = h;
    D_8016F3F0 = h;
    D_8016F3D4[0] = p->unk10;
    D_8016F3E8[0] = D_8016F3E4[0] = (u8 *)h + h->e[0].c;
    q = &h->e[p->unk27].a;
    D_8016F3E0[0] = (u8 *)h + h->e[0].b;
    D_8016F3DC[0] = D_8016F3D8[0] = (u8 *)h + *q;
    return h;
}
