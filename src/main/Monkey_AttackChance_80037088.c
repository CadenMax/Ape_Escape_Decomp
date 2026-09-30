#include "ctx.h"
#include "monkey.h"

typedef struct Sub8 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Sub8;

typedef struct Struct800B4DB0 {
    u8 pad0[0x20];
    Sub8 unk20[7];
    u16 unk58;
    u8 pad5A[0x88 - 0x5A];
} Struct800B4DB0;

extern Struct800B4DB0 *D_800B4DB0_monParams;
extern Monkey *D_800B4DC8_curMonkey;

s32 Monkey_AttackChance_80037088(s16 attack) {
    Monkey *m;

    m = D_800B4DC8_curMonkey;
    if (m->unkD4 <= 0) {
        return D_800B4DB0_monParams[m->id].unk20[attack].unk0;
    }
    if (attack == 7) {
        return D_800B4DB0_monParams[m->id].unk58 * 100;
    }
}
