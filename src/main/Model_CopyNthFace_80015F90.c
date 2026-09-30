#include "ctx.h"

typedef struct {
    u8 pad0[0x16];
    u16 unk16;
} Hdr;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
    s32 unkC;
    s32 unk10;
    u16 unk14;
    u16 unk16;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
} Prim;

typedef struct {
    Hdr *unk0;
    s32 *unk4;
    Prim *unk8;
} Obj;

typedef struct {
    s32 tag;
    s32 xy0;
    s32 pad8;
    s32 uv0;
    s32 xy1;
    s32 uv1;
    s32 xy2;
    u16 uv2;
    u16 pad1E;
    s32 pad20;
    u16 uv3;
} OutA;

typedef struct {
    s32 tag;
    s32 xy0;
    s32 pad8;
    s32 uv0;
    s32 xy1;
    s32 pad14;
    s32 uv1;
    s32 xy2;
    s32 pad20;
    u16 uv2;
    u16 pad26;
    s32 xy3;
    s32 pad2C;
    u16 uv3;
} OutB;

// Finds the n-th prim with code `code` (0x2C FT4 or 0x3C GT4) in the model's prim list and copies its vertex xy and uv words into a GPU packet; returns 1 if found. No callers.
s32 Model_CopyNthFace_80015F90(Obj *arg0, void *arg1, s32 code, s32 n) {
    s32 k;
    s32 i;
    Prim *p;
    s32 cnt;
    s32 *v;

    k = 0;
    p = arg0->unk8;
    cnt = arg0->unk0->unk16;
    v = arg0->unk4;
    for (i = 0; i < cnt; i++) {
        if (p->unk3 == code) {
            if (k == n) {
                switch (code & 0xFC) {
                case 0x2C:
                    ((OutA *)arg1)->xy0 = v[p->unk18];
                    ((OutA *)arg1)->uv0 = p->unkC;
                    ((OutA *)arg1)->uv1 = p->unk10;
                    ((OutA *)arg1)->uv2 = p->unk14;
                    ((OutA *)arg1)->uv3 = p->unk16;
                    return 1;
                case 0x3C:
                    ((OutB *)arg1)->xy0 = v[p->unk18];
                    ((OutB *)arg1)->xy1 = v[p->unk19];
                    ((OutB *)arg1)->xy2 = v[p->unk1A];
                    ((OutB *)arg1)->xy3 = v[p->unk1B];
                    ((OutB *)arg1)->uv0 = p->unkC;
                    ((OutB *)arg1)->uv1 = p->unk10;
                    ((OutB *)arg1)->uv2 = p->unk14;
                    ((OutB *)arg1)->uv3 = p->unk16;
                    return 1;
                }
                return 0;
            }
            k++;
        }
        p = (Prim *)((u8 *)p + p->unk1 * 4);
    }
    return 0;
}
