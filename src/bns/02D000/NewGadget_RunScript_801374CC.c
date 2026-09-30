#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    u8 pad0[0x5C];
    u16 unk5C;
    s16 unk5E;
    u8 pad60[0x70 - 0x60];
    u16 unk70;
    u16 unk72;
    Entry *unk74;
    u16 unk78;
    u16 unk7A;
    u16 unk7C;
    u16 unk7E;
    u16 unk80;
    u16 unk82;
    u16 unk84;
    u16 unk86;
} Obj;

typedef struct TEnt {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} TEnt;

typedef struct TTab {
    s32 count;
    TEnt ents[1];
} TTab;

typedef struct Script {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xC - 4];
    s32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 pad16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 pad1E;
    u16 *pc;
    u16 *unk24;
    u8 pad28[0x30 - 0x28];
    TTab *unk30;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    s32 unk44;
    s32 unk48;
    u8 pad4C[0x50 - 0x4C];
    u16 unk50;
    u8 pad52[0x58 - 0x52];
    u32 unk58;
    s32 unk5C;
} Script;

typedef struct Event {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    s8 unk6;
    s8 unk7;
} Event;

typedef struct Sys {
    u8 pad0[0x128];
    u16 unk128;
} Sys;

extern Script D_80138CE0_textCursor;
extern Obj D_80138D40_models[];
extern Event D_80138BBC_textEvents[];
extern u8 D_80138AEC_strings[];

extern void NewGadget_CopyVramTile_80137D48(s32);
extern void NewGadget_PlayXA_80138464(void);
extern u8 *NewGadget_NthString_801361D8(u8 *, s32);
extern void NewGadget_PrintBold_80137330(u8 *);
extern void NewGadget_DrawGadget_801380D4(void);
extern void NewGadget_DrawText_80137210(u8 *);
extern void NewGadget_AnimateTexture_801373A0(void);

void NewGadget_RunScript_801374CC(void) {
    Script *s;
    u16 *pc;
    u16 op;
    s16 n;
    s32 k;
    s32 d;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 i;
    s32 v;
    Event *e;
    s32 found;
    s32 cnt;
    TEnt *t;

    s = &D_80138CE0_textCursor;
    pc = s->pc;
    found = 0;
    if (s->unk58 & 1) {
        v = s->unk5C;
        cnt = s->unk30->count;
        t = s->unk30->ents;
        if (v <= 0xFFFE) {
            v++;
        }
        for (i = 0; i < cnt; i++) {
            if (t[i].unk2 >= v) {
                found = 1;
            }
        }
        D_80138CE0_textCursor.unk5C = v;
        if (!found) {
            D_80138CE0_textCursor.unk58 |= 2;
        }
    }
    while ((s16)*pc != 0x3FC0) {
        op = *pc;
        switch (op & 0x3FC0) {
        case 0x40:
            n = op & 0x3F;
            switch (n) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                pc++;
                D_80138D40_models[n].unk80 = *pc++;
                D_80138D40_models[n].unk82 = *pc++;
                D_80138D40_models[n].unk84 = *pc++;
                D_80138D40_models[n].unk86 = *pc;
                break;
            case 17:
                pc++;
                D_80138CE0_textCursor.unk10 = *pc++;
                D_80138CE0_textCursor.unk12 = *pc++;
                D_80138CE0_textCursor.unk14 = *pc;
                break;
            case 16:
                pc++;
                D_80138CE0_textCursor.unk18 = *pc++;
                D_80138CE0_textCursor.unk1A = *pc++;
                D_80138CE0_textCursor.unk1C = *pc;
                break;
            case 19:
                pc++;
                D_80138CE0_textCursor.unk34 = *pc++;
                D_80138CE0_textCursor.unk36 = *pc++;
                D_80138CE0_textCursor.unk38 = *pc++;
                D_80138CE0_textCursor.unk3A = *pc;
                break;
            case 18:
                pc++;
                D_80138CE0_textCursor.unk3C = *pc++;
                D_80138CE0_textCursor.unk3E = *pc++;
                D_80138CE0_textCursor.unk40 = *pc++;
                D_80138CE0_textCursor.unk42 = *pc;
                break;
            }
            break;
        case 0x80:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_80138D40_models[n].unk78 = *pc++;
                D_80138D40_models[n].unk7A = *pc++;
                D_80138D40_models[n].unk7C = *pc++;
                D_80138D40_models[n].unk7E = *pc;
            }
            break;
        case 0x0:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_80138D40_models[n].unk72 = *pc;
            }
            break;
        case 0x140:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_80138D40_models[n].unk70 = *pc;
            }
            break;
        case 0x180:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                k = (s16)*pc;
                D_80138D40_models[n].unk5E = k;
                D_80138D40_models[n].unk5C = D_80138D40_models[n].unk74[k].unk0;
                D_80138D40_models[n].unk70 = k;
            }
            break;
        case 0x1C0:
            pc++;
            D_80138CE0_textCursor.unk44 = (s16)*pc;
            break;
        case 0x200:
            if (D_80138CE0_textCursor.unk44 != 0) {
                D_80138CE0_textCursor.unk44--;
                goto done;
            }
            break;
        case 0xC0:
            pc++;
            D_80138BBC_textEvents[(s16)*pc].unk7 = 1;
            break;
        case 0x100:
            pc++;
            D_80138BBC_textEvents[(s16)*pc].unk7 = 0;
            break;
        case 0x240:
            D_80138CE0_textCursor.unk24 = pc + 1;
            break;
        case 0x280:
            pc = D_80138CE0_textCursor.unk24;
            goto done;
        case 0x2C0:
            pc++;
            NewGadget_CopyVramTile_80137D48((s16)*pc++);
            continue;
        case 0x300:
            D_80138CE0_textCursor.unk58 = 1;
            break;
        case 0x340:
            if (!(D_80138CE0_textCursor.unk58 & 2)) {
                D_80138CE0_textCursor.unk44--;
                goto done;
            }
            break;
        case 0x3C0:
            NewGadget_PlayXA_80138464();
            break;
        }
        pc++;
    }
done:
    D_80138CE0_textCursor.pc = pc;
    if (D_80138CE0_textCursor.unk48 != 7) {
        NewGadget_AnimateTexture_801373A0();
    }
    d = D_80138CE0_textCursor.unk3A;
    if (d > 0) {
        s32 dx, dy, dz;
        dx = (D_80138CE0_textCursor.unk34 - D_80138CE0_textCursor.unk10) / d;
        dy = (D_80138CE0_textCursor.unk36 - D_80138CE0_textCursor.unk12) / d;
        dz = (D_80138CE0_textCursor.unk38 - D_80138CE0_textCursor.unk14) / d;
        D_80138CE0_textCursor.unk3A = --d;
        D_80138CE0_textCursor.unk10 += dx;
        D_80138CE0_textCursor.unk12 += dy;
        D_80138CE0_textCursor.unk14 += dz;
    }
    d = D_80138CE0_textCursor.unk42;
    if (d > 0) {
        s32 dx, dy, dz;
        dx = (D_80138CE0_textCursor.unk3C - D_80138CE0_textCursor.unk18) / d;
        dy = (D_80138CE0_textCursor.unk3E - D_80138CE0_textCursor.unk1A) / d;
        dz = (D_80138CE0_textCursor.unk40 - D_80138CE0_textCursor.unk1C) / d;
        D_80138CE0_textCursor.unk42 = --d;
        D_80138CE0_textCursor.unk18 += dx;
        D_80138CE0_textCursor.unk1A += dy;
        D_80138CE0_textCursor.unk1C += dz;
    }
    do {
    for (e = D_80138BBC_textEvents; e->unk7 >= 0; e++) {
        if ((u8)e->unk7 == 0) {
            continue;
        }
        D_80138CE0_textCursor.unk0 = e->unk0;
        D_80138CE0_textCursor.unk2 = e->unk2;
        switch (e->unk6) {
        case 0:
            NewGadget_DrawText_80137210(NewGadget_NthString_801361D8(D_80138AEC_strings, e->unk4));
            break;
        case 1:
            NewGadget_PrintBold_80137330(NewGadget_NthString_801361D8(D_80138AEC_strings, e->unk4));
            break;
        case 2:
            NewGadget_DrawGadget_801380D4();
            break;
        }
    }
    } while (0);
}
