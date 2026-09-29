#include "ctx.h"

typedef struct {
    u16 unk0;
    s16 unk2;
    s32 unk4;
} Struct16C;

typedef struct {
    u8 pad0[0x1E];
    u16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
} Entry;

typedef struct {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} SubEntry;

typedef struct {
    u8 pad0[0x1E];
    SubEntry entries[12];
    u8 pad7E[0xA];
} Slot;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[2];
    u32 unk4;
} Struct8;

typedef struct {
    u8 pad0[0x5C];
    s16 unk5C;
    u8 pad5E[0x78 - 0x5E];
    u8 unk78;
    u8 pad79[3];
    u8 unk7C;
    u8 pad7D[1];
    s16 unk7E;
    u8 pad80[0x96 - 0x80];
    s16 unk96;
    u8 pad98[0x128 - 0x98];
    s16 unk128;
    u8 pad12A[0x16C - 0x12A];
    Struct16C *unk16C;
    u8 pad170[4];
    u16 unk174;
    u8 pad176[0x20C - 0x176];
    s32 unk20C;
    u8 pad210[0x222 - 0x210];
    s8 unk222;
} StructMain;

extern StructMain *D_800B4DC8_curMonkey;
extern Slot *D_800B4DB0;
extern Struct8 D_800AEC94[];
extern Struct8 D_800AEA20_monkeyActionInfo[];

extern int func_80032EA4(void);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern void func_800331D0(void);
extern u16 func_80032E50(void);
extern s32 func_800356E0(void);
extern s32 func_80037088(s32);
extern s32 func_800339EC(void);

s32 func_8003712C(s16 arg0) {
    Entry *e;
    Struct8 *cfg;
    u16 rnd;

    if (arg0 == 1) {
        if (D_800B4DC8_curMonkey->unk174 != 0) {
            return 0;
        }
    }

    e = (Entry *)(D_800B4DC8_curMonkey->unk7C * 0x88 + (u32)D_800B4DB0 + arg0 * 8);
    if (e->unk1E == 0) {
        return 0;
    }
    if (D_800B4DC8_curMonkey->unk20C < e->unk22) {
        return 0;
    }
    if (e->unk24 < D_800B4DC8_curMonkey->unk20C) {
        return 0;
    }

    rnd = func_80032E50() % 100;
    if (rnd < func_80037088(arg0)) {
        cfg = &D_800AEC94[arg0];
        D_800B4DC8_curMonkey->unk222 = cfg->unk0 * D_800B4DB0[D_800B4DC8_curMonkey->unk7C].entries[arg0].unk0;
        if (arg0 == 1) {
            D_800B4DC8_curMonkey->unk174 = 0x5A;
        }
        if (func_800339EC() == 0) {
            D_800B4DC8_curMonkey->unk78 = cfg->unk1;
            if (((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->unk78].unk4 >> 2) & 1) == 0) {
                D_800B4DC8_curMonkey->unk96 = 0;
                D_800B4DC8_curMonkey->unk128 = 0xC;
            }
            func_800331D0();
            if (arg0 == 0 || arg0 == 5) {
                D_800B4DC8_curMonkey->unk5C = D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk0 + 4;
                D_800B4DC8_curMonkey->unk7E = D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk0;
            }
            if (arg0 != 7) {
                return 1;
            }
            Monkey_QueueVoice_80033764(func_800356E0(), 0);
        }
        return 1;
    }
    return 0;
}
