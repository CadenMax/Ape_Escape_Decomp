#include "ctx.h"
#include "sound.h"

typedef struct SoundEntry8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} SoundEntry8;

typedef struct UnkStruct8008850C {
    s16 unk0;
    s16 unk2;
    s8 pad4[0xC];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s32 unk18;
} UnkStruct8008850C;

extern SoundEntry8 D_800B2DC8_seTable[];
extern SoundState D_800BF730_sound;
extern char D_800A635C_strSndLoopGetErrorAdd[];
extern char D_800A6320_strSndErrorOnLoop[];

extern UnkStruct8008850C *Sound_AllocLoopSlot_800882A8(void);
extern s16 Snd_PlaySEEx_800A3298(s16, s16, s16, s16, s32, s32);
extern s16 Snd_PlaySE_800A3238(s32, s32, s32);
extern void func_800A3800();

// Starts a looping sound and returns its handle (error text: "Sound Loop Table
// Get Error ADD"). Monkey_Draw uses it for sound 0x602D; Sound_StopLoop ends it.
s32 Sound_StartLoop_8008839C(s32 arg0, s32 sound, s32 arg2) {
    s16 *tbl;
    SoundEntry8 *base;
    SoundEntry8 *p;
    UnkStruct8008850C *obj;
    s16 idx;
    s32 handle;

    idx = sound & 0xFFF;
    tbl = D_800BF730_sound.bank;
    base = D_800B2DC8_seTable;
    p = &base[idx];
    if (tbl[p->unk0] >= 0) {
        obj = Sound_AllocLoopSlot_800882A8();
        if (obj == 0) {
            func_800A3800(D_800A635C_strSndLoopGetErrorAdd, idx);
            return -1;
        }
        if (arg0 == 0) {
            handle = Snd_PlaySE_800A3238(tbl[p->unk0], p->unk2, p->unk4);
        } else {
            handle = Snd_PlaySEEx_800A3298(tbl[p->unk0], p->unk2, p->unk4, 1, 1, 0x1000);
        }
        if (handle >= 0) {
            obj->unk0 = sound;
            obj->unk10 = arg2;
            obj->unk2 = handle;
            obj->unk12 = 1;
            return handle;
        }
        func_800A3800(D_800A6320_strSndErrorOnLoop, idx, D_800B2DC8_seTable[idx].unk2, D_800B2DC8_seTable[idx].unk4);
    }
    return -1;
}
