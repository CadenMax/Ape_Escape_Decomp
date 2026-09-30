#include "ctx.h"
#include "sound.h"

typedef struct Hdr {
    u8 pad0[0x10];
    s32 unk10;
    u8 pad14[0xC];
    s32 unk20;
} Hdr;

extern SndSeq D_800F5B80[];
extern SndCtl D_800F7680;
extern s32 *D_800E1930;
extern u8 *D_800E1914;
extern u16 *D_800E1918;
extern u8 *D_800B4EA0;
extern u8 *D_800B4EA4;
extern u8 *D_800B4EA8;
extern u8 *D_800B4EB0;

u8 Snd_LookupProgram_8009D950(u8 ch) {
    SndSeq *p;
    SndCtl *ctrl;
    s32 *h;
    u8 *e;
    u8 *base;
    u16 k;

    p = D_800F5B80;
    p = &p[ch];
    ctrl = &D_800F7680;
    if ((*(u32 *)&p->loaded & 0xFF00FF00) == 0x01000000) {
        h = D_800E1930 + 8;
        if (*h != -1) {
            base = ctrl->bank;
            D_800B4EA8 = base + *h + (D_800E1918[D_800E1914[p->pos + 3] + 0xC9] + 0x190);
            { u16 *q = &D_800E1918[D_800E1914[p->pos + 3] + 0xC9];
            D_800B4EA4 = base + *h;
            D_800B4EA0 = base + *h + (ch * 16 + 16);
            D_800B4EB0 = (u8 *)(*q + (s32)(base + *h)) + 0x198; }
            ch = 1;
            goto end;
        }
    }
    if (p->playing == 0 || p->sePlaying == 1) {
        return 0;
    }
    k = p->status & 0xF;
    if (p->status < 0xA0) {
        e = (u8 *)(k * 16 + (s32)D_800E1914);
        if (D_800E1918[e[0x12] + 1] == 0xFFFF || D_800E1918[0] < e[0x12] || *(D_800E1930 + 4) == -1) {
            ch = 0;
            goto end;
        }
    }
    ch = 1;

    { u8 *e2;
    D_800B4EA8 = (u8 *)(*(D_800E1930 + 4) + (s32)ctrl->bank + D_800E1918[(e2 = (u8 *)(k * 16 + (s32)D_800E1914))[0x12] + 1]);
    { u16 *q = &D_800E1918[e2[0x12] + 1];
    D_800B4EA4 = p->data;
    D_800B4EA0 = p->data + (k * 16 + 16);
    D_800B4EB0 = (u8 *)(*(D_800E1930 + 4) + (s32)ctrl->bank + *q + 8); } }
end:
    return ch;
}
