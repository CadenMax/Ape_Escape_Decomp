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

extern UnkStruct8008850C *Sound_AllocLoopSlot_800882A8(void);
extern s32 Sound_PlayLooped_800879B8(s16, s16);
extern void func_800A3800(char *, s16);
extern char D_800A635C_strSndLoopGetErrorAdd[];

// Plays SE id with Sound_PlayLooped, then claims a second loop-table slot for the same id and handle; stage-module callers only.
s32 Sound_PlayLoopedTracked_80088590(s16 arg0, s16 arg1) {
    s32 idx;
    UnkStruct8008850C *slot;

    idx = Sound_PlayLooped_800879B8(arg0, arg1);
    if (idx < 0) {
        return -1;
    }
    slot = Sound_AllocLoopSlot_800882A8();
    if (slot == 0) {
        func_800A3800(D_800A635C_strSndLoopGetErrorAdd, arg1);
        return -1;
    }
    slot->unk0 = arg1;
    slot->unk2 = idx;
    slot->unk12 = 1;
    return idx;
}
