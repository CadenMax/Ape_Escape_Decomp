#include "ctx.h"
#include "sound.h"

typedef struct SoundEntry {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
} SoundEntry;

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

extern SoundState D_800BF730_sound;
extern SoundEntry D_800B2DC8_seTable[];
extern char D_800A6320_strSndErrorOnLoop[];
extern char D_800A633C_strSndLoopGetError[];

extern UnkStruct8008850C *Sound_AllocLoopSlot_800882A8(void);
extern s16 Snd_PlaySEEx_800A3298(s32, s32, s32, s32, s32, s32);
extern s16 Snd_PlaySE_800A3238(s32, s32, s32);
extern void func_800A3800();

s32 Sound_PlayLooped_800879B8(s32 arg0, s32 sound) {
    s16 *tbl;
    SoundEntry *base;
    SoundEntry *p;
    s16 idx;
    s16 i;
    s32 id;
    s32 handle;
    UnkStruct8008850C *e;

    idx = sound & 0xFFF;
    tbl = D_800BF730_sound.bank;
    base = D_800B2DC8_seTable;
    p = &base[idx];
    id = tbl[p->unk0];
    if (id < 0) {
        return -1;
    }
    if (arg0 == 0) {
        handle = Snd_PlaySE_800A3238(id, p->unk2, p->unk4);
    } else {
        handle = Snd_PlaySEEx_800A3298(id, p->unk2, p->unk4, 1, 1, 0x1000);
    }
    if (handle < 0) {
        i = idx;
        func_800A3800(D_800A6320_strSndErrorOnLoop, i, D_800B2DC8_seTable[i].unk2, D_800B2DC8_seTable[i].unk4);
        return -1;
    }
    if ((sound & ~0xFFF) == 0) {
        e = Sound_AllocLoopSlot_800882A8();
        if (e == 0) {
            func_800A3800(D_800A633C_strSndLoopGetError);
            return -1;
        }
        e->unk0 = sound;
        e->unk2 = handle;
        e->unk12 = 1;
        e->unk16 = arg0;
    }
    return handle;
}
