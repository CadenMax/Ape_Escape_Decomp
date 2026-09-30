#include "ctx.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
} SubA;

typedef struct {
    /* 0x00 */ SubA unk0;
    /* 0x14 */ SubA unk14;
} StructA;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
} SubB;

typedef struct {
    /* 0x00 */ SubB unk0;
    /* 0x0C */ SubB unkC;
} StructB;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ u16 unkE;
} Entry;

extern s16 D_8015DA08_messageTimers[];
extern s16 D_80144E60_messageX[];
extern s16 D_80144E70_messageY[];
extern u8 *D_80155920_messageText[];
extern Entry D_8013832C_bannerTable[];
extern StructA D_80141D30_bannerSprites;
extern StructB D_80140518_bannerDrawMode;

extern s16 D_801558C0_messagePrio[];
extern u8 D_80137F24_propGlyphs[];
extern u8 D_80138024_propGlyphsExt[];
extern void func_80128098(StructA *);
extern void func_80127FD8(StructA *, s32);
extern void func_80128008(StructA *, s32);
extern void func_80128148(StructB *, s32, s32, s32, s32);

void Ski_ShowMessage_80101A6C(s16 slot, u8 *msg, s16 time, s16 prio) {
    Entry *e;
    u16 t0;
    u16 t2;
    u16 t4;
    u16 t6;
    u16 t8;
    u16 tA;
    u16 tE;
    s16 i;
    s16 w;
    s16 flag;
    u8 c;

    if (slot >= 8) {
        return;
    }
    for (; slot < 8; slot += 2) {
        if (D_8015DA08_messageTimers[slot] == 0) {
            break;
        }
        if (prio != 0 && D_801558C0_messagePrio[slot] == prio) {
            break;
        }
    }
    if (slot >= 8) {
        return;
    }
    if (time == 0) {
        for (; slot < 6; slot += 2) {
            D_8015DA08_messageTimers[slot] = D_8015DA08_messageTimers[slot + 2];
            D_80144E60_messageX[slot] = D_80144E60_messageX[slot + 2];
            D_80144E70_messageY[slot] = D_80144E70_messageY[slot + 2];
            D_80155920_messageText[slot] = D_80155920_messageText[slot + 2];
        }
        D_8015DA08_messageTimers[slot] = 0;
        return;
    }
    if (msg[0] == 0x1F) {
        e = &D_8013832C_bannerTable[msg[1]];
        D_80144E60_messageX[slot] = e->unk0;
        D_80144E70_messageY[slot] = e->unk2;
        if (slot == 0) {
            t0 = e->unk0;
            t2 = e->unk2;
            t4 = e->unk4;
            t6 = e->unk6;
            t8 = e->unk8;
            tA = e->unkA;
            tE = e->unkE;

            func_80128098(&D_80141D30_bannerSprites);
            func_80127FD8(&D_80141D30_bannerSprites, 0);
            func_80128008(&D_80141D30_bannerSprites, 1);

            D_80141D30_bannerSprites.unk0.unk4 = 0x80;
            D_80141D30_bannerSprites.unk0.unk5 = 0x80;
            D_80141D30_bannerSprites.unk0.unk6 = 0x80;
            D_80141D30_bannerSprites.unk0.unk8 = t0;
            D_80141D30_bannerSprites.unk0.unkA = t2;
            D_80141D30_bannerSprites.unk0.unk10 = t4;
            D_80141D30_bannerSprites.unk0.unk12 = t6;
            D_80141D30_bannerSprites.unk0.unkC = t8;
            D_80141D30_bannerSprites.unk0.unkD = tA;
            D_80141D30_bannerSprites.unk0.unkE = tE;

            func_80128148(&D_80140518_bannerDrawMode, 0, 0, e->unkC, 0);

            D_80141D30_bannerSprites.unk14 = D_80141D30_bannerSprites.unk0;
            D_80140518_bannerDrawMode.unkC = D_80140518_bannerDrawMode.unk0;
        }
    } else {
        flag = 0;
        i = w = flag;
        if (msg[0] != 0) {
            do {
                c = msg[i];
                if (c >= 0x20) {
                    if (flag != 0) {
                        if (c < 0x30) {
                            w += 12;
                        } else if (c < 0x60) {
                            { s32 k = D_80137F24_propGlyphs[((msg[i] - 0x20) * 4) | 2]; w += 2; w += k; }
                        } else {
                            w += 2;
                            w += (s8)D_80138024_propGlyphsExt[(msg[i] - 0x60) * 8] + D_80138024_propGlyphsExt[(msg[i] - 0x60) * 8 + 4];
                        }
                    } else {
                        w += 8;
                    }
                }
                if (msg[i] == 0x18) {
                    flag ^= 1;
                }
                i++;
            } while (msg[i] != 0);
        }
        D_80144E60_messageX[slot] = 0xA0 - w / 2;
        D_80144E70_messageY[slot] = 0x70 - flag * 4;
    }
    D_80155920_messageText[slot] = msg;
    D_801558C0_messagePrio[slot] = prio;
    D_8015DA08_messageTimers[slot] = time;
}
