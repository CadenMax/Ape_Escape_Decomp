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
    u8 pad28[0x34 - 0x28];
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    s32 unk44;
    u8 pad48[0x50 - 0x48];
    u16 unk50;
    u8 pad52[0x58 - 0x52];
    u32 unk58;
    u32 unk5C;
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

extern Script D_80139B70_textCursor;
extern Obj D_80139BD0_models[];
extern Event D_801399B0_textEvents[];
extern u8 D_80139980_strings[];
extern Sys D_800F4410_gameHi;

extern void Results_CopyVramTile_80137D1C(s32);
extern void Results_PlayXA_80138660(void);
extern u8 *Results_NthString_801361D8(u8 *, s32);
extern void Results_PrintAtCursor_801373F4(u8 *);
extern void Results_DrawMonkeyIcons_80137DC0(void);
extern void Results_DrawBanner_80138368(void);
extern void Results_DrawText_801372CC(u8 *);
extern void Results_DrawRaceReward_801393F0(void);
extern void Results_DrawTimeAttack_8013849C(void);

// Runs the u16 results script (0x3FC0 ends a frame's run), steps the eye/target lerps, then draws every enabled text event.
void Results_RunScript_801374C4(void) {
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

    s = &D_80139B70_textCursor;
    pc = s->pc;
    if (s->unk58 & 1) {
        v = s->unk5C;
        if (v < 0xFFFF) {
            v++;
        }
        s->unk5C = v;
        s->unk58 |= 2;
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
                D_80139BD0_models[n].unk80 = *pc++;
                D_80139BD0_models[n].unk82 = *pc++;
                D_80139BD0_models[n].unk84 = *pc++;
                D_80139BD0_models[n].unk86 = *pc;
                break;
            case 17:
                pc++;
                D_80139B70_textCursor.unk10 = *pc++;
                D_80139B70_textCursor.unk12 = *pc++;
                D_80139B70_textCursor.unk14 = *pc;
                break;
            case 16:
                pc++;
                D_80139B70_textCursor.unk18 = *pc++;
                D_80139B70_textCursor.unk1A = *pc++;
                D_80139B70_textCursor.unk1C = *pc;
                break;
            case 19:
                pc++;
                D_80139B70_textCursor.unk34 = *pc++;
                D_80139B70_textCursor.unk36 = *pc++;
                D_80139B70_textCursor.unk38 = *pc++;
                D_80139B70_textCursor.unk3A = *pc;
                break;
            case 18:
                pc++;
                D_80139B70_textCursor.unk3C = *pc++;
                D_80139B70_textCursor.unk3E = *pc++;
                D_80139B70_textCursor.unk40 = *pc++;
                D_80139B70_textCursor.unk42 = *pc;
                break;
            }
            break;
        case 0x80:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_80139BD0_models[n].unk78 = *pc++;
                D_80139BD0_models[n].unk7A = *pc++;
                D_80139BD0_models[n].unk7C = *pc++;
                D_80139BD0_models[n].unk7E = *pc;
            }
            break;
        case 0x0:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_80139BD0_models[n].unk72 = *pc;
            }
            break;
        case 0x140:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_80139BD0_models[n].unk70 = *pc;
            }
            break;
        case 0x400:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                D_80139BD0_models[n].unk70 = D_80139B70_textCursor.unk50;
            }
            break;
        case 0x180:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                k = (s16)*pc;
                D_80139BD0_models[n].unk5E = k;
                D_80139BD0_models[n].unk5C = D_80139BD0_models[n].unk74[k].unk0;
                D_80139BD0_models[n].unk70 = k;
            }
            break;
        case 0x1C0:
            pc++;
            D_80139B70_textCursor.unk44 = (s16)*pc;
            break;
        case 0x200:
            if (D_80139B70_textCursor.unk44 != 0) {
                D_80139B70_textCursor.unk44--;
                goto done;
            }
            break;
        case 0x380:
            if (D_80139B70_textCursor.unk5C < (s16)pc[1]) {
                goto done;
            }
            pc++;
            break;
        case 0xC0:
            pc++;
            D_801399B0_textEvents[(s16)*pc].unk7 = 1;
            break;
        case 0x240:
            D_80139B70_textCursor.unk24 = pc + 1;
            break;
        case 0x280:
            pc = D_80139B70_textCursor.unk24;
            goto done;
        case 0x2C0:
            pc++;
            Results_CopyVramTile_80137D1C((s16)*pc++);
            continue;
        case 0x3C0:
            pc++;
            Results_PlayXA_80138660();
            continue;
        case 0x300:
            D_80139B70_textCursor.unk58 = 1;
            break;
        }
        pc++;
    }
done:
    D_80139B70_textCursor.pc = pc;
    d = D_80139B70_textCursor.unk3A;
    if (d > 0) {
        s32 dx, dy, dz;
        dx = (D_80139B70_textCursor.unk34 - D_80139B70_textCursor.unk10) / d;
        dy = (D_80139B70_textCursor.unk36 - D_80139B70_textCursor.unk12) / d;
        dz = (D_80139B70_textCursor.unk38 - D_80139B70_textCursor.unk14) / d;
        D_80139B70_textCursor.unk3A = --d;
        D_80139B70_textCursor.unk10 += dx;
        D_80139B70_textCursor.unk12 += dy;
        D_80139B70_textCursor.unk14 += dz;
    }
    d = D_80139B70_textCursor.unk42;
    if (d > 0) {
        s32 dx, dy, dz;
        dx = (D_80139B70_textCursor.unk3C - D_80139B70_textCursor.unk18) / d;
        dy = (D_80139B70_textCursor.unk3E - D_80139B70_textCursor.unk1A) / d;
        dz = (D_80139B70_textCursor.unk40 - D_80139B70_textCursor.unk1C) / d;
        D_80139B70_textCursor.unk42 = --d;
        D_80139B70_textCursor.unk18 += dx;
        D_80139B70_textCursor.unk1A += dy;
        D_80139B70_textCursor.unk1C += dz;
    }
    for (e = D_801399B0_textEvents; e->unk7 >= 0; e++) {
        if ((u8)e->unk7 == 0) {
            continue;
        }
        D_80139B70_textCursor.unk0 = e->unk0;
        D_80139B70_textCursor.unk2 = e->unk2;
        switch (e->unk6) {
        case 0:
            D_80139B70_textCursor.unkC = 0x20;
            Results_DrawText_801372CC(Results_NthString_801361D8(D_80139980_strings, e->unk4));
            break;
        case 1:
            Results_PrintAtCursor_801373F4(Results_NthString_801361D8(D_80139980_strings, e->unk4));
            break;
        case 2:
            Results_DrawMonkeyIcons_80137DC0();
            break;
        case 3:
            Results_DrawBanner_80138368();
            break;
        case 4:
            D_80139B70_textCursor.unkC = 0x10;
            Results_DrawText_801372CC(Results_NthString_801361D8(D_80139980_strings, e->unk4));
            break;
        case 5:
            if (D_800F4410_gameHi.unk128 == 0x19) {
                Results_DrawRaceReward_801393F0();
            } else {
                Results_DrawTimeAttack_8013849C();
            }
            break;
        }
    }
}
