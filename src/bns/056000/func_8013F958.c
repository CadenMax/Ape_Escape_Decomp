#include "ctx.h"
#include "player.h"

typedef struct Sub {
    /* 0x00 */ char pad0[4];
    /* 0x04 */ u16 unk4;
} Sub;

typedef struct Obj {
    /* 0x00 */ char pad0[0x24];
    /* 0x24 */ u16 unk24;
    /* 0x26 */ char pad26[0x6];
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ char pad2E[0x2E];
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ char pad5E[0x21];
    /* 0x7F */ s8 unk7F;
    /* 0x80 */ s8 unk80;
    /* 0x81 */ char pad81[0x7];
    /* 0x88 */ Sub *unk88;
    /* 0x8C */ char pad8C[0x8];
    /* 0x94 */ s16 unk94;
    /* 0x96 */ s16 unk96;
    /* 0x98 */ s16 unk98;
} Obj;

extern Player D_800EC2A0_player;

extern void func_8013F89C(Obj *);
extern void Obj_TurnToward_8005687C(Obj *, s16, s16, s16, s32);

void func_8013F958(Obj *arg0) {
    arg0->unk80 = 3;
    arg0->unk7F = 1;
    arg0->unk5C = arg0->unk88->unk4;
    arg0->unk98 = 0;
    arg0->unk96 = 0;
    arg0->unk94 = 0;
    func_8013F89C(arg0);
    Obj_TurnToward_8005687C(arg0, (s16)(D_800EC2A0_player.posX - arg0->unk24), (s16)(D_800EC2A0_player.posZ - arg0->unk2C), 0, 0x1000);
}
