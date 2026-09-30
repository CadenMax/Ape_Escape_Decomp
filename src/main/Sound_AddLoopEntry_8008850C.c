#include "ctx.h"

typedef struct UnkStruct8008850C {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s8 pad4[0xC];
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s32 unk18;
} UnkStruct8008850C;

extern char D_800A635C_strSndLoopGetErrorAdd[];
extern UnkStruct8008850C *Sound_AllocLoopSlot_800882A8();
extern void func_800A3800(char *, s32);

s16 Sound_AddLoopEntry_8008850C(s32 sound, s32 arg1, s32 arg2) {
    UnkStruct8008850C *p;
    s32 id;

    id = sound & 0xFFF;
    p = Sound_AllocLoopSlot_800882A8();
    if (p == 0) {
        func_800A3800(D_800A635C_strSndLoopGetErrorAdd, id);
        return -1;
    }
    p->unk2 = -1;
    p->unk12 = 0;
    p->unk0 = sound;
    p->unk10 = arg1;
    p->unk18 = arg2;
    return p->unk14;
}
