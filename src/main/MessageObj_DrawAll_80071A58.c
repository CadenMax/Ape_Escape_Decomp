#include "ctx.h"
#include "gte_extra.h"
#include "game.h"

/* DQA = 0x40, DQB = 0 through $t0 (hand-written, gte_extra.h style) */
#define gte_SetDQ40( ) __asm__ volatile (  \
        "addiu  $8, $0, 0x40;"             \
        "ctc2   $8, $27;"                  \
        "addu   $8, $0, $0;"               \
        "ctc2   $8, $28"                   \
        : : : "$8" )

/* MAC0, SZ3, SXY2 read into general registers */
#define gte_ReadMac0SZ3SXY2( r0, r1, r2 ) __asm__ volatile ( \
        "mfc2   %0, $24;"                                    \
        "mfc2   %1, $19;"                                    \
        "mfc2   %2, $14"                                     \
        : "=r"( r0 ), "=r"( r1 ), "=r"( r2 ) )

typedef struct {
    s16 type;
    s16 unk2;
    SVECTOR pos;
    SVECTOR rot;
    u16 timer;
    u16 state;
} Entry;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0xC];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x2C];
    s16 unk5C;
    u8 pad5E[0x12];
} Obj;

typedef struct {
    s32 count;
    Obj obj[2];
    Entry entries[4];
    s32 unk144;
    u8 unk148;
    u8 unk149;
    u8 unk14A;
    u8 unk14B;
} Base;

extern Base D_800BBD10_messageObjs;
extern Obj D_800BBD14_messageModel;
extern Obj D_800BBD84_messageModel2;
extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern s32 D_800E7DC0_projVerts[];
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern void Matrix_FromDirXZ_80014824(void *, s32);
extern void Model_PoseBones_800157A0(Obj *, s32);
extern void Model_ProjectVerts_80016A80(Obj *);
extern void Model_DrawWithClut_80017DB4(void *, s32 *, Obj *, s32);
extern void Shadow_Draw_8001F624(s32 *, s32, s32, s32);
extern s32 MessageObj_IsReadDone_8007165C(void);
extern void Player_EndFreeze_8007BCFC(void);
extern void MessageObj_FreeText_80071614(void);
extern void MsgWin_SetText_8008E000(s32);

// // Game_InGame per frame: animates and draws the up-to-4 message objects D_800BBD10_messageObjs with the models of room sections 16/17, shows the text once loaded (MsgWin_SetText), and ends the playback when the window closes.
void MessageObj_DrawAll_80071A58(void) {
    Entry *e;
    Obj *o;
    s32 n;
    s32 i;
    s32 t;
    s32 r;
    s32 z;
    s32 sxy;
    s32 x, y;
    s32 flag;
    Base *b;

    n = D_800BBD10_messageObjs.count;
    if (n == 0) {
        return;
    }
    for (i = 0; i < n; i++) {
        e = &D_800BBD10_messageObjs.entries[i];
        func_8002FB20(&D_800E7980_viewMatrix);
        func_8002FB50(&D_800E7980_viewMatrix);
        gte_ldv0_m(&e->pos);
        gte_SetDQ40();
        gte_rtps();
        t = e->timer + 1;
        switch (e->type) {
        case 0:
        case 1:
            switch (e->state) {
            case 0:
                if (t >= 0x1D) {
                    t = 0;
                }
                break;
            case 1:
                if (t >= 0x59) {
                    t = 0;
                    e->state = 0;
                }
                break;
            }
            D_800BBD10_messageObjs.obj[0].unk5C = t;
            break;
        case 2:
            switch (e->state) {
            case 0:
                if (t >= 0x3A) {
                    t = 0;
                }
                break;
            case 1:
                if (t >= 0x58) {
                    t = 0;
                    e->state = 0;
                }
                break;
            }
            D_800BBD10_messageObjs.obj[1].unk5C = t;
            if (e->pos.pad > 0) {
                e->pos.pad--;
            }
            break;
        }
        e->timer = t;
        gte_ReadMac0SZ3SXY2(r, z, sxy);
        r >>= 16;
        if ((u32)(z - 1) < 0xF60) {
            x = (s16)sxy;
            y = sxy >> 16;
            if (x + r >= 0 && x - r < 0x181 && y + r >= 0 && y - r < 0x101) {
                flag = 0;
                switch (e->type) {
                case 1:
                    flag = 0x40;
                case 0:
                    o = &D_800BBD14_messageModel;
                    break;
                default:
                    o = &D_800BBD84_messageModel2;
                    break;
                }
                o->x = e->pos.vx;
                o->y = e->pos.vy;
                o->z = e->pos.vz;
                Matrix_FromDirXZ_80014824(&e->rot, o->unk14);
                Model_PoseBones_800157A0(o, 1);
                Model_ProjectVerts_80016A80(o);
                Model_DrawWithClut_80017DB4(D_800EC410_game.ot, D_800E7DC0_projVerts, o, flag);
                Shadow_Draw_8001F624(&o->x, e->pos.vy, 0x40, 0);
            }
        }
    }
    if (D_800BBD10_messageObjs.unk149 == 2 && MessageObj_IsReadDone_8007165C() == 1) {
        Player_EndFreeze_8007BCFC();
        MessageObj_FreeText_80071614();
        D_800EC410_game.freezeFlags = 0;
    }
    b = &D_800BBD10_messageObjs;
    if ((*(u32 *)&b->unk148 & 0xFFFF00) == 0x10100) {
        MsgWin_SetText_8008E000(b->unk144);
        b->unk149 = 2;
    }
}
