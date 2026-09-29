#include "ctx.h"

typedef struct Obj {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0x60 - 0x18];
    u8 unk60[0x78 - 0x60];
    u8 unk78;
    u8 pad79;
    u8 unk7A;
    u8 pad7B;
    u8 unk7C;
    u8 pad7D[0x90 - 0x7D];
    u16 unk90;
    u8 pad92[0xD5 - 0x92];
    u8 unkD5;
    u8 padD6[0xF0 - 0xD6];
    s16 unkF0;
    u8 padF2[0x14C - 0xF2];
    s32 unk14C;
    u8 pad150[0x160 - 0x150];
    s32 unk160;
    u8 pad164[0x24A - 0x164];
    u16 unk24A;
} Obj;

typedef struct Slot {
    u16 unk0;
    u16 unk2;
    u8 pad4[4];
} Slot;

typedef struct Struct4DB0 {
    u16 unk0;
    u8 pad2[0x1C - 0x2];
    Slot unk1C[8];
    u8 pad5C[0x88 - 0x5C];
} Struct4DB0;

typedef struct Tbl {
    s16 unk0;
    s16 unk2;
    u8 pad4[4];
} Tbl;

typedef struct Snd {
    s32 unk0[4];
} Snd;

typedef struct UnkEC410Entry {
    s8 unk0[16504];
} UnkEC410Entry;

typedef struct UnkEC410 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s8 unk10[0x70];
    UnkEC410Entry entries[1];
} UnkEC410;

typedef struct UnkEC410Hi {
    u8 pad[0x812E];
    u16 unk812E;
} UnkEC410Hi;

extern Obj *D_800B4DC8_curMonkey;
extern Struct4DB0 *D_800B4DB0;
extern UnkEC410 D_800EC410;
extern s32 D_800E7DC0;
extern Tbl D_800AEC94[];
extern u8 D_800AECD8[];
extern Snd D_800F46F0[];
extern Snd D_800F4770;
extern Snd D_800EC240;
extern Snd D_800EC180;

extern s32 func_80033C20(void);
extern void func_8001486C(void *, s32);
extern void func_80014824(void *, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_80030E80(s32, VECTOR *);
extern void func_80015524(Obj *, s32);
extern void Model_ProjectVerts_80016A80(Obj *);
extern s32 func_80033A0C(void);
extern void Model_Draw_80017CF4(void *, s32 *, Obj *);
extern void func_80017DB4(void *, s32 *, Obj *, s32);
extern void func_80039C58(void);
extern void func_80039E70(Snd *);
extern s32 Sound_StartLoop_8008839C(s32, s32, s32);
extern void Sound_StopLoop_800881A8(s32, s32);

// Animates and draws D_800B4DC8_curMonkey (state 4, or state 3 on every third
// frame): steps the animation, builds its matrices and renders the model for
// its level of detail (+0xD5). While the action (+0x78) is 0x1A it keeps sound
// 0x602D playing.
void Monkey_Draw_80039EF4(void) {
    VECTOR v;
    Snd *snd;
    s16 i;
    s32 k;
    s32 t;
    UnkEC410 *g;
    u8 *a;

    if (D_800B4DC8_curMonkey->unk7A == 4 || (D_800B4DC8_curMonkey->unk7A == 3 && (D_800B4DC8_curMonkey->unk90 % 3) == 0)) {
        if (func_80033C20() != 0) {
            func_8001486C(D_800B4DC8_curMonkey->unk60, D_800B4DC8_curMonkey->unk14);
        } else {
            func_80014824(D_800B4DC8_curMonkey->unk60, D_800B4DC8_curMonkey->unk14);
        }
        if (D_800B4DC8_curMonkey->unkF0 <= 0) {
            k = D_800B4DC8_curMonkey->unkF0;
            if ((D_800B4DC8_curMonkey->unk24A & 3) == 2) {
                v.vx = v.vy = v.vz = func_8002FC40(k << 10);
            } else if ((D_800B4DC8_curMonkey->unk24A & 3) == 1) {
                v.vx = v.vy = v.vz = func_8002FB70(k << 10);
            }
            if ((D_800B4DC8_curMonkey->unk24A & 3) == 1 || (D_800B4DC8_curMonkey->unk24A & 3) == 2) {
                func_80030E80(D_800B4DC8_curMonkey->unk14, &v);
            }
        }
        func_80015524(D_800B4DC8_curMonkey, 3);
        Model_ProjectVerts_80016A80(D_800B4DC8_curMonkey);
        if (func_80033A0C() != 0) {
            Model_Draw_80017CF4(&D_800EC410.entries[D_800EC410.unkC], &D_800E7DC0, D_800B4DC8_curMonkey);
        } else if (D_800B4DC8_curMonkey->unkD5 == 3) {
            func_80017DB4(&D_800EC410.entries[D_800EC410.unkC], &D_800E7DC0, D_800B4DC8_curMonkey, 0);
        } else {
            func_80039C58();
            a = (u8 *)&D_800EC410.entries[D_800EC410.unkC];
            func_80017DB4(a + 0x10, &D_800E7DC0, D_800B4DC8_curMonkey,
                          D_800B4DC8_curMonkey->unk14C + D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unk0);
        }
        if (((UnkEC410Hi *)&D_800EC410)->unk812E == 0x46) {
            func_80039E70(&D_800F4770);
        }
        if (((UnkEC410Hi *)&D_800EC410)->unk812E == 0x24) {
            if (D_800B4DC8_curMonkey->unk78 == 0x1A) {
                snd = &D_800EC240;
                if (D_800B4DC8_curMonkey->unk160 == -1) {
                    D_800B4DC8_curMonkey->unk160 = Sound_StartLoop_8008839C(1, 0x602D, D_800B4DC8_curMonkey->unk7C);
                }
            } else {
                snd = &D_800EC180;
                if (D_800B4DC8_curMonkey->unk160 != -1) {
                    Sound_StopLoop_800881A8(0x602D, D_800B4DC8_curMonkey->unk160);
                    D_800B4DC8_curMonkey->unk160 = -1;
                }
            }
            func_80039E70(snd);
        }
        if (D_800B4DC8_curMonkey->unk78 != 0x1E && D_800B4DC8_curMonkey->unk78 != 0x20) {
            for (i = 0; i < 8; i++) {
                if (D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unk1C[i].unk2 != 0) {
                    k = D_800AEC94[i].unk2;
                    if (k != -1) {
                        func_80039E70(&D_800F46F0[k]);
                    }
                }
            }
        }
        if (func_80033A0C() == 0 && D_800B4DC8_curMonkey->unkD5 != 3) {
            func_80039E70(&D_800F46F0[D_800AECD8[D_800B4DB0[D_800B4DC8_curMonkey->unk7C].unk0 >> 6]]);
        }
    }
}
