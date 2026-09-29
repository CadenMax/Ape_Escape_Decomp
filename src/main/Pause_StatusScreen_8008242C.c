#include "ctx.h"

typedef struct Game {
    u32 unk0;
    u8 *unk4;
    u32 *unk8;
    u8 pad0C[0x812C - 0xC];
    u16 unk812C;
    u8 pad812E[0x8136 - 0x812E];
    u16 unk8136;
    u8 pad8138[0x814C - 0x8138];
    s32 unk814C;
    s32 unk8150;
    s32 unk8154;
    u8 pad8158[0x816E - 0x8158];
    s16 unk816E;
    u8 pad8170[0x818E - 0x8170];
    s16 unk818E;
    s16 unk8190;
    s16 unk8192;
    u8 pad8194[0x82D4 - 0x8194];
    s8 unk82D4;
    s8 unk82D5;
} Game;

typedef struct Sprt {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct DrTpage {
    u32 tag;
    u32 code;
} DrTpage;

extern Game D_800EC410;
extern u8 D_800B2718[];
extern u8 D_800B2774[];
extern u8 D_800B2780[];
extern u8 D_800B2788[];
extern u8 D_800B279C[];
extern u8 D_800B27BC[];
extern u8 D_800F4518[];

extern s32 Save_LevelStatus_80096660(s32);
extern void func_800829C0(s32, s32);
extern s32 Save_RaceFlags_80096590(s32);
extern s32 Save_LevelCoins_80098090(s32);
extern void func_8008231C(u8 *, s32, s32, s32);
extern void func_80081FAC(s32, s32, s32, s32);
extern s32 func_800822C4(u8 *);
extern void Text_SetPos_8008DE90(s32, s32);
extern void Text_Print_8008DEA8(u8 *);
extern void Hud_DrawTime_8005F9A8(s32, s32, s32);
extern s32 TimeAttack_RankTimes_80097F40(s32);
extern void func_8005F6BC(s32, s32, s32, s32);

#define DIG(d) (((d) < 6) ? (d) + 0x6A : (d) + 0x74)

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }
// Draws the pause STATUS page (stage number and name, best time, monkeys).
// Pause_Run uses func_80082ACC instead when D_800EC410+0x812A == 0xD.
void Pause_StatusScreen_8008242C(void) {
    Game *g;
    Game *g2;
    Sprt *sp;
    DrTpage *dr;
    u32 *ot;
    s32 i;
    s32 v;
    s32 a;
    s32 b;
    s32 d;
    u8 *buf;
    u8 *b2;

    sp = (Sprt *)D_800EC410.unk4;
    ot = D_800EC410.unk8;
    for (i = 0; i < D_800EC410.unk818E; i++) {
        sp->x0 = (i % 8) * 24 + 0x1E;
        sp->y0 = (i / 8) * 24 + 0x66;
        sp->w = 0x20;
        sp->h = 0x20;
        if (i < D_800EC410.unk816E) {
            ((u8 *)sp)[3] = 4;
            sp->code = 0x67;
            v = 0x60;
            if (D_800EC410.unk0 % 10 >= 6) {
                v = 0x40;
            }
            sp->u0 = 0x80;
            sp->v0 = v;
            sp->clut = 0x3A3F;
        } else {
            if (i >= D_800EC410.unk8190 && (Save_LevelStatus_80096660(D_800EC410.unk812C) <= 0 || D_800EC410.unk8136 == 2)) {
                *(u32 *)&sp->r0 = 0x101010;
                ((u8 *)sp)[3] = 4;
                sp->code = 0x64;
            } else {
                ((u8 *)sp)[3] = 4;
                sp->code = 0x67;
            }
            v = 0x60;
            if (D_800EC410.unk0 % 10 >= 6) {
                v = 0x40;
            }
            sp->u0 = 0xA0;
            sp->v0 = v;
            sp->clut = 0x3A7F;
        }
        addp(ot, sp);
        sp++;
    }
    ((u8 *)sp)[3] = 1;
    ((DrTpage *)sp)->code = 0xE100020F;
    addp(ot, sp);
    sp = (Sprt *)((u8 *)sp + 8);
    D_800EC410.unk4 = (u8 *)sp;
    func_800829C0(0x114, 0xB4);
    buf = (u8 *)0x1F800000;
    switch (D_800EC410.unk812C) {
    case 7:
        b = 5;
        a = (Save_RaceFlags_80096590(0x13) & 0x10) ? b : 0;
        break;
    case 0xE:
        b = 5;
        a = (Save_RaceFlags_80096590(0x24) & 0x10) ? b : 0;
        break;
    default:
        a = Save_LevelCoins_80098090(D_800EC410.unk812C);
        b = D_800EC410.unk8192;
        break;
    }
    d = a / 10;
    buf[0] = d + 0x6A;
    d = a - d * 10;
    buf[1] = DIG(d);
    buf[2] = 0x8D;
    d = b / 10;
    buf[3] = d + 0x6A;
    d = b - d * 10;
    buf[4] = DIG(d);
    buf[5] = 0;
    func_8008231C(buf, 0xF1, 0xAC, 1);
    func_80081FAC(0x1E, 0x1E, 0x140, 0xB0);
    func_8008231C(D_800B2774 + 2, 0x4A, 0xB4, 2);
    func_8008231C(D_800B2780, 0x36, 0x40, 2);
    func_8008231C(D_800B2788, 0x112 - (func_800822C4(D_800B2788) >> 1), 0x40, 2);
    b2 = (u8 *)0x1F800000;
    b2[0] = D_800B2718[(g = &D_800EC410)->unk82D4 + 1];
    b2[1] = 0x8B;
    b2[2] = D_800B2718[g->unk82D5 + 1];
    b2[3] = 0;
    func_8008231C(b2, 0x7C, 0x40, 2);
    b2[0] = 0xA;
    b2[1] = 9;
    b2[2] = 0;
    Text_SetPos_8008DE90(0x36, 0xB4);
    Text_Print_8008DEA8((u8 *)0x1F800000);
    if (g->unk8150 != -1) {
        func_8008231C(D_800B279C, 0x112 - (func_800822C4(D_800B279C) >> 1), 0x72, 2);
        Hud_DrawTime_8005F9A8(0xF6, 0x8C, g->unk8150);
        func_8005F6BC(0xDE, 0x84, g->unk8150, TimeAttack_RankTimes_80097F40(g->unk812C));
    } else if (g->unk8154 != -1) {
        func_8008231C(D_800B27BC, 0x112 - (func_800822C4(D_800B27BC) >> 1), 0x72, 2);
        Hud_DrawTime_8005F9A8(0xF6, 0x8C, g->unk8154);
    }
    func_8008231C(D_800F4518, 0x36, 0x52, 1);
    g2 = &D_800EC410;
    Hud_DrawTime_8005F9A8(0xF6, 0x5A, g2->unk814C);
    if (g2->unk812C != 7 && g2->unk812C != 0xE) {
        func_8005F6BC(0xDE, 0x52, g2->unk814C, TimeAttack_RankTimes_80097F40(g2->unk812C));
    }
}
