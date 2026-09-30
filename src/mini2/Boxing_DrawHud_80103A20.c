#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 str[17];
} Msg;

typedef struct {
    u32 tag;
    u8 r;
    u8 g;
    u8 b;
    u8 code;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Tile;

typedef struct {
    u8 pad0[0x4C];
    s32 unk4C;
    s32 unk50;
    u8 pad54[0x3A2 - 0x54];
    s16 unk3A2;
    u8 pad3A4[0x788 - 0x3A4];
    Tile t[5][2];
    u8 pad828[0x828 - 0x828];
} Obj;

extern u8 *D_800BCE4C;
extern u8 D_8012C518[];
extern s16 D_800BCE2C;
extern s16 D_800BCE18;
extern u16 D_800BCE04;
extern s16 D_800BCE0A;
extern s32 D_800BCE0C;
extern s16 D_800BCE94;
extern u8 *D_8012F044[];
extern Obj D_80146380[];
extern void Boxing_DrawText_80102150(Msg *, u8 *, u8 *, s32, s32, s32);
extern void func_8011C3C8(u8 *, void *);
extern void Boxing_DrawSprite_80101F00(u8 *, s32, s32, s32);
extern void Boxing_DrawSpriteList_80101D1C(s32);

static inline void text(s16 arg0, s16 arg1, s16 arg2) {
    Msg m;
    u8 *s;
    s16 i;
    u8 c;

    s = D_8012F044[arg2];
    i = 0;
    do {
        c = *s++;
        if (c == 0) {
            goto done;
        }
        (&m.unk0)[i + 3] = c;
        i++;
    } while (i < 15);
done:
    (&m.unk0)[i + 3] = -1;
    m.unk0 = -0xFD;
    m.unk2 = arg0;
    m.unk4 = arg1;
    Boxing_DrawText_80102150(&m, D_800BCE4C + 0x38, D_8012C518, 0, D_800BCE2C, D_800BCE18);
}

void Boxing_DrawHud_80103A20(s16 arg0) {
    s16 k;
    Obj *o;
    s32 fa;
    s32 fb;
    s32 v;
    s32 w;
    s16 a;
    s16 b;
    s32 f;

    if ((D_800BCE04 & 0xB10) == 0x200) {
        text(0x14, 0xD4, D_80146380[0].unk3A2);
        text(0x412C, 0xD4, D_80146380[1].unk3A2);
        for (k = 0; k < 2; k++) {
            o = &D_80146380[k];
            v = (o->unk4C << 3) >> 4;
            w = (o->unk50 << 3) >> 4;
            fa = v & 0x3F;
            fb = w & 0x3F;
            a = (s16)v >> 6;
            if (a < 0) {
                fa = 0;
                a = 0;
            }
            b = (s16)w >> 6;
            if (b < 0) {
                fb = 0;
                b = 0;
            }
            o->t[1][D_800BCE94].w = b - a;
            o->t[0][D_800BCE94].w = a;
            o->t[2][D_800BCE94].w = 0x80 - b;
            if (k != 0) {
                o->t[0][D_800BCE94].x = 0xB4;
                o->t[1][D_800BCE94].x = a + 0xB4;
                o->t[2][D_800BCE94].x = b + 0xB4;
                o->t[3][D_800BCE94].x = a + 0xB4;
                o->t[4][D_800BCE94].x = b + 0xB4;
            } else {
                o->t[0][D_800BCE94].x = 0x8C - a;
                o->t[1][D_800BCE94].x = 0x8C - b;
                o->t[2][D_800BCE94].x = 0xC;
                o->t[3][D_800BCE94].x = 0x8B - a;
                o->t[4][D_800BCE94].x = 0x8B - b;
            }
            f = fa;
            if (f != 0) {
                (o->t[3] + D_800BCE94)->r = o->t[1][0].r - (((o->t[1][0].r - o->t[0][0].r) * f) >> 6);
                (o->t[3] + D_800BCE94)->g = o->t[1][0].g - (((o->t[1][0].g - o->t[0][0].g) * f) >> 6);
                (o->t[3] + D_800BCE94)->b = o->t[1][0].b - (((o->t[1][0].b - o->t[0][0].b) * f) >> 6);
                func_8011C3C8(D_800BCE4C + 0x38, &o->t[3][D_800BCE94]);
            }
            f = fb;
            if (f != 0) {
                (o->t[4] + D_800BCE94)->r = o->t[2][0].r - (((o->t[2][0].r - o->t[1][0].r) * f) >> 6);
                (o->t[4] + D_800BCE94)->g = o->t[2][0].g - (((o->t[2][0].g - o->t[1][0].g) * f) >> 6);
                (o->t[4] + D_800BCE94)->b = o->t[2][0].b - (((o->t[2][0].b - o->t[1][0].b) * f) >> 6);
                func_8011C3C8(D_800BCE4C + 0x38, &o->t[4][D_800BCE94]);
            }
            func_8011C3C8(D_800BCE4C + 0x38, &o->t[0][D_800BCE94]);
            func_8011C3C8(D_800BCE4C + 0x38, &o->t[1][D_800BCE94]);
            func_8011C3C8(D_800BCE4C + 0x38, &o->t[2][D_800BCE94]);
        }
        Boxing_DrawSprite_80101F00(D_800BCE4C + 0x38, -0x7F60, 0xE0, 0x1E);
    }
    if (D_800BCE0A != 0) {
        if (arg0 != 0) {
            D_800BCE0A--;
        }
        Boxing_DrawSpriteList_80101D1C(D_800BCE0C);
    }
}
