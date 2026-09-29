#include "ctx.h"

typedef struct Unk8013C100 {
    u8 unk0;
    u8 unk1;
    u8 unk2[0x12];
    u32 unk14;
    u32 unk18;
} Unk8013C100;

typedef struct {
    u8 draw[0x5C];
    u8 disp[0x14];
    u32 ot[0x1001];
    u8 pad[4];
} DrawBuf;

typedef struct {
    u32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    DrawBuf buf[2];
} GfxCtx;

typedef struct {
    u8 pad[0x158];
    u16 unk158;
    u16 pad15A;
    s32 unk15C;
} PadCtx;

extern GfxCtx D_800EC410;
extern PadCtx D_800E53E0;
extern s32 D_8013C4F0;
extern Unk8013C100 *D_8013C4F4;
extern s32 D_8013C520;
extern s32 D_8013C524;
extern void (*D_8013C21C[])(u16 *, u16 *);

extern s32 func_80136684(s32 *, s32);
extern s32 func_80025D84(void *);
extern void func_80025C80(s32, void *);
extern void func_8013644C(void *, s32);
extern s32 func_80136E68(void *, void *);
extern void func_80136A38(s32);
extern void func_80028654(s32);
extern s32 func_8002E540(s32);
extern void func_8005DF78(void);
extern void func_80139E80(void);
extern void Effects_Update_80069C4C(void);
extern void func_8006AA58(void);
extern void func_80025ED0(u16 *);
extern void func_80025F80(s16 *, s16 *);
extern void func_800286EC(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void func_80013254(s32);

s32 func_80136074(s32 arg0) {
    u16 *sp10;
    s32 tp;
    s32 sp14;
    s16 sp18;
    s16 sp1A;
    s32 flag;
    u32 pad;
    u32 cnt;
    u32 prev;
    s32 t;
    s32 old;
    u16 *p;
    u32 n;

    flag = 0;
    pad = flag;
    cnt = flag;
    while (func_80136684(&D_8013C4F0, arg0) != 0) {
    }
    func_80025C80(func_80025D84(&D_8013C4F4->unk18) + 5, &D_8013C4F4->unk18);
    func_8013644C(&D_8013C4F4->unk18, D_8013C4F0);
    tp = func_80136E68(&sp10, &sp14);
    if (tp != 0) {
        func_80136A38(2);
        return 1;
    }
    func_80028654(1);
    t = func_8002E540(-1);
    D_800EC410.unk0 = 1;
    while (1) {
        func_8005DF78();
        p = sp10;
        while (*p != 0) {
            do {
            D_8013C21C[((u8 *)p)[2]](p, p + 2);
            } while (0);
            p += *p;
        }
        func_80139E80();
        Effects_Update_80069C4C();
        func_8006AA58();
        if (p[1] == 0xFFFF) {
            break;
        }
        if (D_8013C4F4->unk14 != 0 && D_800EC410.unk0 >= D_8013C4F4->unk14) {
            func_80136A38(0);
            return 1;
        }
        func_80025ED0(sp10);
        if (prev != pad && (pad & 0x860)) {
            func_80136A38(1);
            return 1;
        }
        D_800EC410.unk0++;
        if (func_80136E68(&sp10, &sp14) != 0) {
            func_80136A38(1);
            return 1;
        }
        if (flag) {
            n = cnt >> 1;
            flag = 0;
            cnt -= n * 2;
            do {
                func_80025F80(&sp18, &sp1A);
                if (sp1A >= 4) {
                    func_80025ED0(sp10);
                    if (func_80136E68(&sp10, &sp14) != 0) {
                        func_80136A38(1);
                        return 1;
                    }
                }
            } while (--n);
        }
        func_800286EC(0);
        D_8013C524 = D_8013C520;
        func_80028F1C(&D_800EC410.buf[D_800EC410.unkC].disp);
        tp = t;
        func_80028D50(&D_800EC410.buf[D_800EC410.unkC].draw);
old = func_8002E540(-1); n = tp; t = old; cnt += t - n;
        if (cnt >= 3) {
            flag = 1;
        }
        func_80028CE0(&((DrawBuf *)((u8 *)&D_800EC410 + D_800EC410.unkC * sizeof(DrawBuf)))->ot[0xFFF + 4]);
        func_80028CE0((u8 *)&D_800EC410 + D_800EC410.unkC * sizeof(DrawBuf) + 0x4080);
        func_80013254(0);
        prev = pad;
        pad = D_800E53E0.unk158 | (D_800E53E0.unk15C << 16);
    }
    func_800286EC(0);
    func_8002E540(D_8013C524);
    func_80028F1C(&D_800EC410.buf[D_800EC410.unkC].disp);
    func_80028D50(&D_800EC410.buf[D_800EC410.unkC].draw);
    func_80136A38(0);
    return 0;
}
