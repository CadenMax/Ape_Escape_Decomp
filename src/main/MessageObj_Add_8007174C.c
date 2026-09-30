#include "ctx.h"

typedef struct Vec4s {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec4s;

typedef struct UnkEntry {
    s16 unk0;
    s16 unk2;
    Vec4s unk4;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} UnkEntry;

typedef struct UnkBBD10 {
    s32 count;
    u8 unk4[0xE0];
    UnkEntry entries[8];
} UnkBBD10;

extern UnkBBD10 D_800BBD10_messageObjs;

extern void func_800A37E0(s32) __attribute__((noreturn));
extern s16 func_8002FB70(s32);
extern s16 func_8002FC40(s32);

// Adds {type, pos, angle} to D_800BBD10_messageObjs.entries (max 4, else func_800A37E0(1)) and returns its index; only caller the gimmick handler MessageObj_Init_80091140, which skips it in timed stages (Stage_IsTimed).
s32 MessageObj_Add_8007174C(s32 type, Vec4s *pos, s32 angle) {
    s32 count;
    UnkEntry *entry;

    count = D_800BBD10_messageObjs.count;
    if (count == 4) {
        func_800A37E0(1);
    }
    entry = &D_800BBD10_messageObjs.entries[count];
    entry->unk0 = type;
    entry->unk2 = angle;
    entry->unk4 = *pos;
    entry->unk14 = 0;
    entry->unk16 = 0;
    entry->unkC = func_8002FB70(angle);
    entry->unkE = 0;
    entry->unk10 = func_8002FC40(angle);
    entry->unk4.pad = 0;
    D_800BBD10_messageObjs.count = count + 1;
    return count;
}
