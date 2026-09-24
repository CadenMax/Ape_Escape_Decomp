#include "ctx.h"

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 pad18;
    s32 unk1C;
    s32 unk20;
} Hdr;

typedef struct {
    s32 unk0;
    Hdr *unk4;
    s32 unk8;
} Ent;

typedef struct {
    u8 pad0[3];
    u8 unk3;
    s32 pad4;
    Hdr *unk8;
} State;

extern Ent D_8017E4C0[];
extern State D_801806C0;
extern Hdr *D_8017EBB0;
extern u16 *D_8017EBAC;
extern u8 *D_8017EB98;
extern u8 *D_8017EBA0;

s32 func_80130000(u8 id, u8 prog, u8 key) {
    State *s;
    Hdr *h;
    u16 *t;
    s32 off;
    s32 ret;

    s = &D_801806C0;
    h = D_8017E4C0[id].unk4;
    s->unk8 = h;
    D_8017EBB0 = h;
    off = h->unk20;
    D_8017EBAC = t = (u16 *)((u8 *)h + h->unk1C);
    if (off != -1 && !(id & 0x80) && s->unk3 != 0 && D_8017E4C0[id].unk0 == 1 && t[0] >= prog) {
        u32 sh = 1;
        u32 hf;
        if (t[prog + 1] != 0xFFFF && t[t[prog + 1] >> sh] >= key) {
            D_8017EB98 = (u8 *)h + off;
            D_8017EBA0 = (u8 *)h + h->unk14;
            hf = t[prog + 1] >> 1;
            ret = (s32)((u8 *)h + h->unk1C) + t[key + hf + 1];
            goto end;
        }
    }
    ret = 0;
end:
    return ret;
}
