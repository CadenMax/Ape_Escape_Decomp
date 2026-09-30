#include "ctx.h"
#include "sound.h"

typedef struct Hdr {
    u8 pad0[0x10];
    s32 unk10;
    u8 pad14[0xC];
    s32 unk20;
} Hdr;

extern SndSeq D_8017EBB8[];
extern SndCtl D_801806C0;
extern s32 *D_8017EBB0;
extern u8 *D_8017EB94;
extern u16 *D_8017EB98;
extern u8 *D_8018070C;
extern u8 *D_80180708;
extern u8 *D_80180700;
extern u8 *D_80180704;

u8 Snd_LookupProgram_8012F084(u8 ch) {
    SndSeq *p;
    SndCtl *ctrl;
    s32 *h;
    u8 *e;
    u8 *base;
    u16 k;

    p = D_8017EBB8;
    p = &p[ch];
    ctrl = &D_801806C0;
    if ((*(u32 *)&p->loaded & 0xFF00FF00) == 0x01000000) {
        h = D_8017EBB0 + 8;
        if (*h != -1) {
            base = ctrl->bank;
            D_80180700 = base + *h + (D_8017EB98[D_8017EB94[p->pos + 3] + 0xC9] + 0x190);
            { u16 *q = &D_8017EB98[D_8017EB94[p->pos + 3] + 0xC9];
            D_80180708 = base + *h;
            D_8018070C = base + *h + (ch * 16 + 16);
            D_80180704 = (u8 *)(*q + (s32)(base + *h)) + 0x198; }
            ch = 1;
            goto end;
        }
    }
    k = p->status & 0xF;
    if (p->status < 0xA0) {
        e = (u8 *)(k * 16 + (s32)D_8017EB94);
        if (D_8017EB98[e[0x12] + 1] == 0xFFFF || D_8017EB98[0] < e[0x12] || *(D_8017EBB0 + 4) == -1) {
            ch = 0;
            goto end;
        }
    }
    ch = 1;

    { u8 *e2;
    D_80180700 = (u8 *)(*(D_8017EBB0 + 4) + (s32)ctrl->bank + D_8017EB98[(e2 = (u8 *)(k * 16 + (s32)D_8017EB94))[0x12] + 1]);
    { u16 *q = &D_8017EB98[e2[0x12] + 1];
    D_80180708 = p->data;
    D_8018070C = p->data + (k * 16 + 16);
    D_80180704 = (u8 *)(*(D_8017EBB0 + 4) + (s32)ctrl->bank + *q + 8); } }
end:
    return ch;
}
