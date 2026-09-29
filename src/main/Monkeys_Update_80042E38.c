#include "ctx.h"

typedef struct {
    u8 pad0[0x7A];
    u8 unk7A;
    u8 pad7B[0x154 - 0x7B];
    s32 unk154;
    s16 unk158;
    u8 pad15A[0x248 - 0x15A];
    union {
        u32 w;
        struct {
            u32 b0 : 21;
            u32 f21 : 1;
            u32 rest : 10;
        } b;
    } unk248;
    u8 pad24C[4];
} Monkey;

typedef struct {
    s32 unk0;
    u8 pad4[0x8100 - 4];
    s32 unk8100;
    u8 pad8104[0x818C - 0x8104];
    s16 unk818C;
} UnkEC410;

extern UnkEC410 D_800EC410;
extern s32 D_800AEC3C;
extern u32 D_800AEC40;
extern s16 D_800AEC46_aliveMonkeys;
extern s16 D_800AECF0;
extern s16 D_800AECF2;
extern u8 D_800B4DB4;
extern Monkey *D_800B4DC8_curMonkey;
extern Monkey D_800E55C0_monkeys[];

extern s32 func_80033A0C(void);
extern s32 func_80033CA0(void);
extern void Monkeys_ThinkNear_800424F4(void);
extern void Monkeys_UpdateNear_80042B88(void);
extern void func_8003A354(void);
extern void func_800337E4(void);
extern void Monkeys_SelectNearest_800426E4(void);

// Per-frame monkey driver, called by Game_InGame. Walks the 8 slots of
// D_800E55C0_monkeys (setting D_800B4DC8_curMonkey), then, while the room has
// monkeys (D_800EC410+0x818C > 0), updates the near set and re-picks it with
// Monkeys_SelectNearest when the count changes or every 30 frames.
s32 Monkeys_Update_80042E38(void) {
    s16 i;

    D_800AEC3C++;
    if (func_80033A0C() != 0) {
        D_800AEC40 = D_800AEC3C;
    } else {
        D_800AEC40 = D_800EC410.unk0;
    }
    for (i = 0; i < 8; i++) {
        D_800B4DC8_curMonkey = &D_800E55C0_monkeys[i];
        if (D_800B4DC8_curMonkey->unk248.b.f21 == 1) {
            if (D_800B4DC8_curMonkey->unk7A != 4 || func_80033CA0() == 0) {
                D_800B4DC8_curMonkey->unk154 = -1;
                D_800B4DC8_curMonkey->unk248.w &= ~0x200000;
            }
        }
        if (D_800B4DC8_curMonkey->unk158 > 0) {
            D_800B4DC8_curMonkey->unk158--;
        }
    }
    if (D_800B4DB4 == 0 && D_800EC410.unk818C > 0) {
        if (!(D_800EC410.unk8100 & 2)) {
            Monkeys_ThinkNear_800424F4();
        }
        Monkeys_UpdateNear_80042B88();
        func_8003A354();
        func_800337E4();
        if (D_800AECF0 != D_800EC410.unk818C || D_800AECF2 != D_800AEC46_aliveMonkeys || D_800AEC40 % 30 == 0) {
            Monkeys_SelectNearest_800426E4();
        }
        D_800AECF0 = D_800EC410.unk818C;
        D_800AECF2 = D_800AEC46_aliveMonkeys;
    }
}
