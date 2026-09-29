#include "ctx.h"
#include "tag24.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 unk0;
    u8 *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 code;
} Tpage;

extern GfxCtx D_800EC410;
extern s32 D_8013FB50;
extern u8 D_8013FB54[];
extern s16 D_8013AF8E;
extern s32 D_800E5548;

extern void func_8013FE14(s32, u8 *);
extern void func_80139484(s32, s32, s32);
extern void func_8013FA28(s32);
extern void func_80139A54(s32);
extern void func_80139A80(void);
extern void Sound_PlaySE_800878D0(s32);
extern s32 func_8013A418(void);

s32 func_8013F838(void) {
    func_8013FE14(D_8013FB50, D_8013FB54);
    func_80139484(0, 0xFE, 0xD8);
    func_80139484(1, 0x112, 0xD8);
    ((Tpage *)D_800EC410.prim)->len = 1;
    ((Tpage *)D_800EC410.prim)->code = 0xE1000217;
    {
        Tag *ot = D_800EC410.buf[D_800EC410.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24m(ot, (u32)D_800EC410.prim << 8);
        setaddr24(D_800EC410.prim, t);
    }
    D_800EC410.prim += sizeof(Tpage);
    func_8013FA28(D_8013FB50 - 2);
    func_80139A54(4);
    func_80139A80();

    if (D_8013AF8E != 1) {
        return 0;
    }
    if (D_800E5548 == 0x1000) {
        Sound_PlaySE_800878D0(0);
        D_8013FB50 -= 1;
        if (D_8013FB50 < 2) {
            D_8013FB50 = 4;
        }
    }
    if (D_800E5548 == 0x4000) {
        Sound_PlaySE_800878D0(0);
        D_8013FB50 += 1;
        if (D_8013FB50 >= 5) {
            D_8013FB50 = 2;
        }
    }
    if (func_8013A418() != 0) {
        switch (D_8013FB50) {
        case 2:
            Sound_PlaySE_800878D0(3);
            return -1;
        case 3:
            Sound_PlaySE_800878D0(3);
            return 1;
        case 4:
            Sound_PlaySE_800878D0(3);
            return 2;
        }
    }
    return 0;
}
