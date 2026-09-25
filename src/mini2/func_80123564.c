#include "ctx.h"

typedef struct Chan {
    u8 unk0;
    u8 pad1[0xB];
    s32 unkC;
    u8 *unk10;
    u8 pad14[0x10];
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27;
    u8 pad28[0xF8];
} Chan;

typedef struct Hdr {
    u8 pad0[0x10];
    s32 unk10;
    u8 pad14[0xC];
    s32 unk20;
} Hdr;

typedef struct SndCtrl {
    u8 pad0[8];
    u8 *unk8;
} SndCtrl;

extern Chan D_8016F3F8[];
extern SndCtrl D_80170F00;
extern s32 *D_8016F3F0;
extern u8 *D_8016F3D4;
extern u16 *D_8016F3D8;
extern u8 *D_80170F4C;
extern u8 *D_80170F48;
extern u8 *D_80170F40;
extern u8 *D_80170F44;

u8 func_80123564(u8 ch) {
    Chan *p;
    SndCtrl *ctrl;
    s32 *h;
    u8 *e;
    u8 *base;
    u16 k;

    p = D_8016F3F8;
    p = &p[ch];
    ctrl = &D_80170F00;
    if ((*(u32 *)&p->unk24 & 0xFF00FF00) == 0x01000000) {
        h = D_8016F3F0 + 8;
        if (*h != -1) {
            base = ctrl->unk8;
            D_80170F40 = base + *h + (D_8016F3D8[D_8016F3D4[p->unkC + 3] + 0xC9] + 0x190);
            { u16 *q = &D_8016F3D8[D_8016F3D4[p->unkC + 3] + 0xC9];
            D_80170F48 = base + *h;
            D_80170F4C = base + *h + (ch * 16 + 16);
            D_80170F44 = (u8 *)(*q + (s32)(base + *h)) + 0x198; }
            ch = 1;
            goto end;
        }
    }
    k = p->unk0 & 0xF;
    if (p->unk0 < 0xA0) {
        e = (u8 *)(k * 16 + (s32)D_8016F3D4);
        if (D_8016F3D8[e[0x12] + 1] == 0xFFFF || D_8016F3D8[0] < e[0x12] || *(D_8016F3F0 + 4) == -1) {
            ch = 0;
            goto end;
        }
    }
    ch = 1;

    { u8 *e2;
    D_80170F40 = (u8 *)(*(D_8016F3F0 + 4) + (s32)ctrl->unk8 + D_8016F3D8[(e2 = (u8 *)(k * 16 + (s32)D_8016F3D4))[0x12] + 1]);
    { u16 *q = &D_8016F3D8[e2[0x12] + 1];
    D_80170F48 = p->unk10;
    D_80170F4C = p->unk10 + (k * 16 + 16);
    D_80170F44 = (u8 *)(*(D_8016F3F0 + 4) + (s32)ctrl->unk8 + *q + 8); } }
end:
    return ch;
}
