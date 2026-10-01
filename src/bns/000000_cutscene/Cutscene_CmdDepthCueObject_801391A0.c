#include "ctx.h"

typedef struct SubA {
    u8 pad0[8];
    u16 count;
} SubA;

typedef struct Ent {
    SubA *unk0;
    s32 *unk4;
    u8 pad8[0x10];
    s32 *unk18;
} Ent;

typedef struct Arg0 {
    u8 pad0[3];
    u8 unk3;
} Arg0;

typedef struct Arg1 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3;
    s32 unk4;
} Arg1;

extern Ent *Cutscene_GetObject_80139950(s32);
extern void func_80031650(s32, s32, s32);
extern void func_80031694(s32 *, s32, s32 *);

void Cutscene_CmdDepthCueObject_801391A0(Arg0 *cmd, Arg1 *args) {
    Ent *ent;
    s32 *a;
    s32 *b;
    s32 i;
    s32 count;
    s32 d;

    ent = Cutscene_GetObject_80139950(cmd->unk3);
    count = ent->unk0->count;
    func_80031650(args->unk0, args->unk1, args->unk2);
    a = ent->unk18;
    b = ent->unk4;
    d = args->unk4;
    for (i = 0; i < count; i++) {
        func_80031694(a++, d, b++);
    }
}
