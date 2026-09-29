#include "ctx.h"

/* IR1..IR3 read one at a time -- local, gte_extra.h style */
#define gte_ReadIR1( r0 ) __asm__ volatile ( "mfc2   %0, $9" : "=r"( r0 ) )
#define gte_ReadIR2( r0 ) __asm__ volatile ( "mfc2   %0, $10" : "=r"( r0 ) )
#define gte_ReadIR3( r0 ) __asm__ volatile ( "mfc2   %0, $11" : "=r"( r0 ) )
#define gte_ReadSZ2( r0 ) __asm__ volatile ( "mfc2   %0, $18" : "=r"( r0 ) )

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x62];
    u16 unk4062;
    u8 pad4064[0x14];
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
    Tag tag;
    u32 c0;
    u32 xy0;
    u32 c1;
    u32 xy1;
    u32 c2;
    u32 xy2;
    u32 term;
} LineG3;

typedef struct {
    u8 pad0[4];
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    u8 pad1C[0x24 - 0x1C];
    s16 flag;
    u8 pad26[0xA0 - 0x26];
    u8 unkA0;
    u8 padA1;
    u8 unkA2;
} Cam;

typedef struct {
    u8 pad0[0x158];
    u32 unk158;
    u8 pad15C[4];
    u32 unk160;
} Pad;

typedef struct {
    u8 pad0[0xC];
    u8 *unkC;
} Obj;

typedef struct {
    u8 pad0[0x10];
    u8 *unk10;
    u8 pad14[0x5E - 0x14];
    u16 unk5E;
} Game;

extern GfxCtx D_800EC410;
extern Pad D_800E53E0;
extern u16 D_800EC2FE_playerState;
extern Cam D_800F51E0_gadgets;
extern u8 D_800E69D6;
extern Obj D_800EC150;
extern MATRIX D_800E9F00;
extern u8 D_800E7DC0[];
extern MATRIX D_800F49D0[];
extern Game D_800EC2A0_player;
extern MATRIX D_800E7980_viewMatrix;
extern s16 D_800F5204;
extern SVECTOR D_800F51E4;
extern SVECTOR D_800F51EC;
extern SVECTOR D_800F51F4;

extern void Gadget_Switch_8007ACC4(s32, s32);
extern void func_8007A38C(void);
extern void func_8007A364(void);
extern void func_800161E0(void *, void *, void *);
extern void Model_Draw_80017CF4(void *, void *, void *);
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);

void func_8009AE40(void) {
    s32 one;
    s32 a, b, c;
    s32 ax, ay, az;
    s32 bx, by, bz;
    s32 z;
    s32 y;
    LineG3 *p;

    if (D_800EC410.buf[1].unk4062 != 0xB && (D_800E53E0.unk158 & D_800E53E0.unk160 & 0x400)) {
        Gadget_Switch_8007ACC4(3, 3);
    }
    if (D_800EC2FE_playerState == 0x83) {
        if (D_800F51E0_gadgets.unkA0 + 1 == 3 && D_800F51E0_gadgets.unkA2 != 0) {
            func_8007A38C();
        }
    } else {
        func_8007A364();
    }
    one = 1;
    if (D_800E69D6 == one) {
        return;
    }
    func_800161E0(&D_800EC150, &D_800E9F00, D_800E7DC0);
    Model_Draw_80017CF4(D_800EC410.buf[D_800EC410.bufIdx].ot, D_800E7DC0, &D_800EC150);
    func_8002FB20(&D_800F49D0[0]);
    func_8002FB50(&D_800F49D0[0]);
    gte_ldv0(D_800EC150.unkC + 8);
    gte_rtv0tr();
    gte_ReadIR1(ax);
    gte_ReadIR2(ay);
    D_800F51E0_gadgets.a.vx = ax;
    gte_ReadIR3(ax);
    D_800F51E0_gadgets.a.vy = ay;
    D_800F51E0_gadgets.a.vz = ax;
    gte_ldv0(D_800EC150.unkC + 0x28);
    gte_rtv0tr();
    gte_ReadIR1(bx);
    gte_ReadIR2(by);
    D_800F51E0_gadgets.b.vx = bx;
    gte_ReadIR3(bx);
    D_800F51E0_gadgets.b.vy = by;
    D_800F51E0_gadgets.b.vz = bx;
    if (D_800F51E0_gadgets.flag == 0) {
        D_800F51E0_gadgets.c.vy = (D_800F51E0_gadgets.b.vy + D_800F51E0_gadgets.a.vy) >> one;
        D_800F51E0_gadgets.c.vz = (D_800F51E0_gadgets.b.vz + D_800F51E0_gadgets.a.vz) >> one;
        D_800F51E0_gadgets.flag = one;
        D_800F51E0_gadgets.c.vx = (D_800F51E0_gadgets.b.vx + D_800F51E0_gadgets.a.vx) >> one;
    } else {
        switch (D_800EC2A0_player.unk5E) {
        case 0x81:
        case 0x82:
        case 0x83:
        case 0x85:
        case 0x86:
            func_8002FB20(&D_800F49D0[1]);
            func_8002FB50(&D_800F49D0[1]);
            gte_ldv0(D_800EC2A0_player.unk10 + 0xA28);
            gte_rtv0tr();
            gte_ReadIR1(a);
            gte_ReadIR2(b);
            D_800F51E0_gadgets.c.vx = a;
            gte_ReadIR3(a);
            D_800F51E0_gadgets.c.vy = b;
            D_800F51E0_gadgets.c.vz = a;
            break;
        default:
            D_800F51E0_gadgets.c.vx = (D_800F51E0_gadgets.c.vx + ((D_800F51E0_gadgets.b.vx + D_800F51E0_gadgets.a.vx) >> 1)) >> 1;
            D_800F51E0_gadgets.c.vy = (D_800F51E0_gadgets.c.vy + ((D_800F51E0_gadgets.b.vy + 0x40 + D_800F51E0_gadgets.a.vy) >> 1)) >> 1;
            D_800F51E0_gadgets.c.vz = (D_800F51E0_gadgets.c.vz + ((D_800F51E0_gadgets.b.vz + D_800F51E0_gadgets.a.vz) >> 1)) >> 1;
            break;
        }
        D_800F5204 = 1;
    }
    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    p = (LineG3 *)D_800EC410.prim;
    gte_ldv3(&D_800F51EC, &D_800F51F4, &D_800F51E4);
    gte_rtpt();
    p->c0 = 0x667788;
    p->c1 = 0xCCBBBB;
    p->tag.len = 7;
    ((u8 *)&p->c0)[3] = 0x58;
    p->c2 = 0x667788;
    p->term = 0x55555555;
    ((u8 *)&p->c2)[3] = 0;
    gte_ReadSZ2(z);
    if (z < 0xA40) {
        gte_stsxy3(&p->xy0, &p->xy1, &p->xy2);
        p->tag.addr = (*(Tag *)((u8 *)(D_800EC410.buf[0].ot + (z >> 2)) + D_800EC410.bufIdx * sizeof(DrawBuf))).addr;
        (*(Tag *)((u8 *)(D_800EC410.buf[0].ot + (z >> 2)) + D_800EC410.bufIdx * sizeof(DrawBuf))).addr = (u32)p;
        p++;
        D_800EC410.prim = (u8 *)p;
    }
}
