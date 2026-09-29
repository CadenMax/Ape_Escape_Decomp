#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x44 - 0x30];
    s16 unk44;
    s16 unk46;
    char pad48[0x5C - 0x48];
    u16 unk5C;
    char pad5E[0x7C - 0x5E];
    s8 unk7C;
    char pad7D[2];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    u16 unk8C;
    char pad8E;
    u8 unk8F;
    char pad90[0xA0 - 0x90];
    s16 unkA0;
    char padA2[0xB0 - 0xA2];
    s16 unkB0;
    char padB2[0xC8 - 0xB2];
    u8 unkC8;
    char padC9[0xE0 - 0xC9];
    u32 unkE0;
} Obj;

typedef struct State {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} State;

typedef struct {
    u8 unk0;
    u8 unk1;
} Counter;

typedef struct {
    u32 frame;
} Gfx;

extern State D_801413F0;
extern Counter D_800E7860;
extern Gfx D_800EC410;
extern u16 D_800AE9D0;

extern void func_8013E74C(Obj *);
extern void func_8013DBF8(void);
extern void func_8005868C(Obj *, s32);
extern void func_80058154(Obj *, s32);
extern void func_8013E680(Obj *);
extern s32 func_8005656C(Obj *, s32, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Obj *, s32);
extern void func_8013E810(Obj *);
extern void Obj_PlaySE_80055424(Obj *, s32);
extern void func_8013E57C(Obj *);
extern void func_8013DF08(void);

void func_8013E86C(Obj *obj) {
    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unkA0 = 0x32;
        obj->unkB0 = 0x5B;
        obj->unkC8 = 0x10;
        obj->unk44 = 0xC8;
        obj->unk46 = 0x12C;
        obj->unk7C = -1;
        obj->unkE0 &= ~0x1000;
        func_8013E74C(obj);
        D_801413F0.unk0 = 0;
        D_801413F0.unk14 = 0;
        D_801413F0.unk4 = 0;
        D_801413F0.unk1C = 0;
        D_801413F0.unk18 = 0;
        D_801413F0.unk20 = 0;
        func_8013DBF8();
        if (obj->unk8C != 0) {
            func_8005868C(obj, 1);
        }
        obj->unk80 = 1;
        obj->unk7F = 0;
        obj->unk5C = obj->unk88[0].unk0;
        obj->unkE0 |= 8;
    }
    func_80058154(obj, obj->unk44);
    if (D_801413F0.unk4 != 0) {
        D_801413F0.unk4--;
    }
    func_8013E680(obj);
    switch (obj->unk80) {
    case 1:
        if (func_8005656C(obj, obj->unk24, obj->unk28, obj->unk2C, 0x300) == 0) {
            obj->unk80 = 2;
            Obj_Countdown_800558AC(obj, 0x1E);
        }
        break;
    case 2:
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            obj->unk80 = 3;
            func_8013E57C(obj);
        }
        break;
    case 3:
        func_8013E810(obj);
        break;
    case 4:
        func_8013E810(obj);
        if (D_800EC410.frame % 5 == 0) {
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            if ((D_800AE9D0 >> 8) & 1) {
                Obj_PlaySE_80055424(obj, 0xB1);
            }
        }
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            D_801413F0.unk0 = 0;
            obj->unk80 = 3;
            func_8013E57C(obj);
        }
        break;
    case 5:
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            if (D_800E7860.unk1 != 0) {
                D_801413F0.unk8 += 4;
                D_801413F0.unkC += D_801413F0.unk8;
                if (D_801413F0.unkC >= 0x118) {
                    obj->unk8F++;
                    D_801413F0.unkC = 0x118;
                    if (D_800E7860.unk1 != 0) {
                        Obj_PlaySE_80055424(obj, 0xB1);
                    }
                    if (obj->unk8F >= 4) {
                        D_801413F0.unk0 = 0;
                        obj->unk80 = 3;
                        D_801413F0.unk4 = 2;
                        D_801413F0.unk20 += 2;
                        if (D_800E7860.unk1 != 0) {
                            func_8013E57C(obj);
                        }
                    } else {
                        D_801413F0.unk8 = -(D_801413F0.unk8 / 4);
                    }
                }
            } else {
                func_8013DF08();
                D_801413F0.unk0 = 0;
                obj->unk80 = 3;
            }
        }
        break;
    }
}
