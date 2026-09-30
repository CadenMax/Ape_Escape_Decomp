#include "ctx.h"
#include "monkey.h"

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

extern Monkey *D_800B4DC8_curMonkey;
extern Slot *D_800B4DB0_monParams;
extern Struct8 D_800AEC94_monkeyAttackSlots[];
extern Struct8 D_800AEA20_monkeyActionInfo[];

extern int Monkey_AnimId_80032EA4(void);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern void Monkey_RestartAnim_800331D0(void);
extern u16 Monkey_Rand_80032E50(void);
extern s32 Monkey_AlertVoice_800356E0(void);
extern s32 Monkey_AttackChance_80037088(s32);
extern s32 Monkey_IsFlying_800339EC(void);

s32 Monkey_TryAttack_8003712C(s16 arg0) {
    Entry *e;
    Struct8 *cfg;
    u16 rnd;

    if (arg0 == 1) {
        if (D_800B4DC8_curMonkey->missileCooldown != 0) {
            return 0;
        }
    }

    e = (Entry *)(D_800B4DC8_curMonkey->id * 0x88 + (u32)D_800B4DB0_monParams + arg0 * 8);
    if (e->unk1E == 0) {
        return 0;
    }
    if (D_800B4DC8_curMonkey->targetDist < e->unk22) {
        return 0;
    }
    if (e->unk24 < D_800B4DC8_curMonkey->targetDist) {
        return 0;
    }

    rnd = Monkey_Rand_80032E50() % 100;
    if (rnd < Monkey_AttackChance_80037088(arg0)) {
        cfg = &D_800AEC94_monkeyAttackSlots[arg0];
        D_800B4DC8_curMonkey->shotsLeft = cfg->unk0 * D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].entries[arg0].unk0;
        if (arg0 == 1) {
            D_800B4DC8_curMonkey->missileCooldown = 0x5A;
        }
        if (Monkey_IsFlying_800339EC() == 0) {
            D_800B4DC8_curMonkey->action = cfg->unk1;
            if (((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->action].unk4 >> 2) & 1) == 0) {
                D_800B4DC8_curMonkey->moveTime = 0;
                D_800B4DC8_curMonkey->moveLen = 0xC;
            }
            Monkey_RestartAnim_800331D0();
            if (arg0 == 0 || arg0 == 5) {
                D_800B4DC8_curMonkey->animFrame = ((Struct16C *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].unk0 + 4;
                D_800B4DC8_curMonkey->animStart = ((Struct16C *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].unk0;
            }
            if (arg0 != 7) {
                return 1;
            }
            Monkey_QueueVoice_80033764(Monkey_AlertVoice_800356E0(), 0);
        }
        return 1;
    }
    return 0;
}
