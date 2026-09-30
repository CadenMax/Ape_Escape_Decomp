#include "ctx.h"
#include "player.h"

typedef struct Anim { u16 unk0; u16 unk2; } Anim;
typedef struct Pos3 { u16 unk0; u16 unk2; u16 unk4; u16 unk6; u16 unk8; u16 unkA; } Pos3;

typedef struct Actor {
    u8 pad00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0x22];
    union { u32 w; u16 h; } unk50;
    u8 pad54[8];
    u16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 pad83[5];
    Anim *unk88;
    u8 pad8C[3];
    u8 unk8F;
    u8 pad90[0x20];
    s16 unkB0;
    u8 padB2[0x1B];
    u8 unkCD;
    u8 unkCE;
} Actor;

extern Player D_800EC2A0_player;
extern Pos3 *func_800721D0(int);
extern int func_80072214(int);
extern int func_80056734(Actor *, int, int, int);
extern void func_80052600(Actor *);
extern void func_80052884(Actor *);
extern void func_8013E8C4(Actor *);
extern void Obj_Countdown_800558AC(Actor *, int);
extern void Obj_TurnToward_8005687C(Actor *, s16, s16, s16, int);
extern void Sound_PlaySE_800878D0(int);
extern void func_8005746C(Actor *, s16, s16, s16);

void func_8013F4B4(Actor *arg0) {
    Pos3 *sp;

    if ((arg0->unk50.w >> 28) != 0xB) {
        return;
    }
    if (arg0->unk81 == 0) {
        return;
    }
    if (arg0->unk80 == 6) {
        return;
    }
    sp = func_800721D0(arg0->unk50.h & 0xFFF);
    if (func_80072214(arg0->unk50.h & 0xFFF) != 2 && func_80056734(arg0, 0xB4, 0, 0) != 0) {
        arg0->unk8F = 0;
        arg0->unkB0 = 0x5B;
        func_80052600(arg0);
        func_80052884(arg0);
        func_8013E8C4(arg0);
        if (arg0->unk81 != 0) {
            arg0->unk80 = 0x14;
            arg0->unk7F = arg0->unkCD;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            arg0->unkCE = arg0->unk7F;
        } else {
            arg0->unk80 = 5;
            Obj_Countdown_800558AC(arg0, 0x1E);
            arg0->unk82 = 0;
        }
        Obj_TurnToward_8005687C(arg0, (s16)(arg0->unk24 - D_800EC2A0_player.posX), (s16)(arg0->unk2C - D_800EC2A0_player.posZ), 0, 0x1000);
        return;
    }
    Sound_PlaySE_800878D0(0x67);
    func_8005746C(arg0, (s16)(sp->unk0 - arg0->unk24), (s16)(arg0->unk28 - sp->unk4), (s16)(sp->unk8 - arg0->unk2C));
}
