#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    VECTOR unk24;
    u8 pad34[0x7A - 0x34];
    u8 unk7A;
    u8 unk7B;
    u8 pad7C[0xEA - 0x7C];
    u16 unkEA;
} Monkey;

typedef struct {
    u8 pad0[0x24];
    VECTOR unk24;
    u8 pad34[0xF2 - 0x34];
    s8 unkF2;
} StructEC2A0;

typedef struct {
    u8 pad0[0x818C];
    s16 unk818C;
} D_800EC410_t;

extern D_800EC410_t D_800EC410;
extern Monkey *D_800E55B0_nearMonkeys[4];
extern Monkey *D_800B4DC8_curMonkey;
extern StructEC2A0 D_800EC2A0_player;
extern u8 D_800F5B04[];
extern void *D_800B4DB8;
extern s8 D_800B4DC4;
extern u32 D_800AEC40;
extern s16 D_800AEC46_aliveMonkeys;

extern s32 Vec_Distance_800346A4(VECTOR *, VECTOR *);
extern s32 func_80033A0C(void);
extern void Monkey_NextGoal_8003ADBC(void);
extern void func_8004088C(void);
extern void func_80039B50(void);
extern void Monkey_Think_800412D0(void);

// Runs Monkey_Think for each monkey in D_800E55B0_nearMonkeys while the room
// has monkeys (D_800EC410+0x818C > 0). Called by Monkeys_Update.
s32 Monkeys_ThinkNear_800424F4(void) {
    s16 i;
    s32 d;

    if (D_800EC410.unk818C > 0) {
        for (i = 0; i < 4; i++) {
            D_800B4DC8_curMonkey = D_800E55B0_nearMonkeys[i];
            if (D_800EC2A0_player.unkF2 == 7 &&
                (d = Vec_Distance_800346A4(&D_800B4DC8_curMonkey->unk24, &D_800EC2A0_player.unk24),
                 Vec_Distance_800346A4(&D_800B4DC8_curMonkey->unk24, (VECTOR *)D_800F5B04) < d)) {
                D_800B4DC4 = 1;
                D_800B4DB8 = D_800F5B04 - 0x24;
            } else {
                D_800B4DC4 = 0;
                D_800B4DB8 = &D_800EC2A0_player;
            }
            if (D_800B4DC8_curMonkey != 0 && D_800B4DC8_curMonkey->unk7A != 2) {
                if (D_800B4DC8_curMonkey->unkEA > 0xA8C) {
                    Monkey_NextGoal_8003ADBC();
                } else if (D_800AEC40 % D_800AEC46_aliveMonkeys == D_800B4DC8_curMonkey->unk7B % D_800AEC46_aliveMonkeys && func_80033A0C() == 0) {
                    func_8004088C();
                }
                func_80039B50();
                Monkey_Think_800412D0();
            }
        }
    }
}
