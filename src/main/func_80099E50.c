#include "ctx.h"
#include "tag24.h"

typedef struct Entry {
    u32 ot[4126];
} Entry;

typedef struct DB {
    u8 pad[0x84];
    u32 ot[1];
    u8 pad88[16504 - 0x88];
} DB;

typedef struct Gfx {
    u32 unk0;
    u8 *prim;
    u32 unk8;
    s32 unkC;
    u8 pad10[0x70];
    Entry unk80[1];
    u8 pad[0x8100 - 0x80 - 16504];
    s32 unk8100;
} Gfx;

typedef struct F51E0 {
    s32 unk0;
    u8 unk4[0x10];
    s16 unk14;
    s16 unk16;
    s32 unk18;
    s32 unk1C;
} F51E0;

typedef struct E53E0 {
    u8 pad0[0x17A];
    u16 unk17A;
    u8 pad17C[0x19C - 0x17C];
    u8 unk19C[4];
} E53E0;

typedef struct EC230 {
    u8 pad0[8];
    s32 unk8;
} EC230;

typedef struct E7DC0 {
    u8 pad0[0x140];
    u16 unk140;
    u16 unk142;
} E7DC0;

typedef struct Sprt {
    u8 tag[3];
    u8 len;
    u32 code;
    u8 pad8[3];
    u8 code2;
    s16 x;
    s16 y;
    u32 uvclut;
    u32 wh;
} Sprt;

extern Gfx D_800EC410;
extern F51E0 D_800F51E0_gadgets;
extern E53E0 D_800E53E0;
extern s16 D_800EC388;
extern EC230 D_800EC230;
extern E7DC0 D_800E7DC0;
extern u8 D_800EC300[];
extern u8 D_800E9F00[];
extern u8 D_800F49D0[];

extern void func_8009A5C8(void *, void *, void *, s32);
extern s32 func_8007CAA8(s32);
extern void func_80066CF0(void *, void *, s32);
extern s32 func_8009A284(void);
extern void func_80020A40(void *, s32, s32, s32, s32);
extern void Model_EmitPrims_800180D8(void *, s32, void *);
extern void Sound_StopSE_80088144(s32, s16);
extern s16 func_800879B8(s32, s32);
extern void func_80087D00(s32, s16, s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern s32 func_8009A25C(s32);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void func_80099E50(void) {
    s32 n;
    u32 *ot;
    u32 c;
    u8 *p;
    F51E0 *f;
    Gfx *g;
    DB *db;

    if (D_800EC410.unk8100 & 1) {
        func_8009A5C8(D_800E9F00, D_800F49D0, D_800F51E0_gadgets.unk4, D_800EC410.unk0 << 7);
        return;
    }
    if (func_8007CAA8(2) != 0 && D_800E53E0.unk17A != 0 && D_800EC388 > 0) {
        func_80066CF0(D_800E53E0.unk19C, D_800F51E0_gadgets.unk4, 0x155);
        n = func_8009A284();
        func_8009A5C8(D_800E9F00, D_800F49D0, D_800F51E0_gadgets.unk4, D_800EC410.unk0 << 7);
        if (n > 0) {
            g = &D_800EC410;
            { Entry *e = g->unk80; ot = (e + g->unkC)->ot + 1; }
            if (n < 0x15) {
                c = n * 8 + 0x20;
            } else {
                c = 0xFF;
            }
            c = c | (((c >> 1) << 16) | ((c >> 1) << 8));
            func_80020A40(&D_800EC230, (D_800EC410.unk0 & 0x1F) << 8, 0, 6, c);
            Model_EmitPrims_800180D8(&D_800EC410.unk80[D_800EC410.unkC], D_800EC230.unk8, &D_800E7DC0);
            p = D_800EC410.prim;
            if (D_800EC410.unk0 % (0x28 - n) < 10) {
                ((Sprt *)p)->len = 5;
                ((Sprt *)p)->code = 0xE100023D;
                ((Sprt *)p)->code2 = 0x67;
                ((Sprt *)p)->x = D_800E7DC0.unk140 - 0xF;
                ((Sprt *)p)->y = D_800E7DC0.unk142 - 0x22;
                ((Sprt *)p)->uvclut = 0x713740A0;
                ((Sprt *)p)->wh = 0x200020;
                addp(ot, p);
                p += 0x18;
            }
            D_800EC410.prim = p;

            if (D_800F51E0_gadgets.unk14 != -1) {
                Sound_StopSE_80088144(0x25, D_800F51E0_gadgets.unk14);
                D_800F51E0_gadgets.unk14 = -1;
            }
            if (D_800F51E0_gadgets.unk16 == -1) {
                D_800F51E0_gadgets.unk16 = func_800879B8(0, 0x26);
            } else {
                func_80087D00(0x26, D_800F51E0_gadgets.unk16, n * 80 + 0x1000);
                Pad_Vibrate_8001418C(1, n * 4 + 0x28, 2);
            }
        } else {
            func_80020A40(&D_800EC230, ((D_800EC410.unk0 & 0x1F) << 8) | 0x20, 0, 6, 0x202020);
            Model_EmitPrims_800180D8(&D_800EC410.unk80[D_800EC410.unkC], D_800EC230.unk8, &D_800E7DC0);

            if (D_800F51E0_gadgets.unk16 != -1) {
                Sound_StopSE_80088144(0x26, D_800F51E0_gadgets.unk16);
                D_800F51E0_gadgets.unk16 = -1;
            }
            if (D_800F51E0_gadgets.unk14 == -1) {
                D_800F51E0_gadgets.unk14 = func_800879B8(0, 0x25);
            }
        }
    } else {
        func_80066CF0(D_800EC300, D_800F51E0_gadgets.unk4, 0x155);
        func_8009A5C8(D_800E9F00, D_800F49D0, D_800F51E0_gadgets.unk4, 0);

        if (D_800F51E0_gadgets.unk14 != -1) {
            Sound_StopSE_80088144(0x25, D_800F51E0_gadgets.unk14);
            D_800F51E0_gadgets.unk14 = -1;
        }
        if (D_800F51E0_gadgets.unk16 != -1) {
            Sound_StopSE_80088144(0x26, D_800F51E0_gadgets.unk16);
            D_800F51E0_gadgets.unk16 = -1;
        }
    }
    if (D_800F51E0_gadgets.unk1C != 0 && func_8009A25C(D_800F51E0_gadgets.unk18) == 0) {
        D_800F51E0_gadgets.unk1C = 0;
    }
}
