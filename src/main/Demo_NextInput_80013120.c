#include "ctx.h"

typedef struct {
    /* 0x000 */ s32 unk0[40];
    /* 0x0A0 */ u8 unkA0[4];
    /* 0x0A4 */ s16 unkA4[40];
    /* 0x0F4 */ u8 unkF4[0x64];
    /* 0x158 */ s32 unk158;
    /* 0x15C */ s32 unk15C;
    /* 0x160 */ s32 unk160;
    /* 0x164 */ u8 pad164[0xC];
    /* 0x170 */ u32 unk170;
} Unk800E53E0;

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 unk3;
} Unk800E5390;

typedef struct {
    s32 unk0;
    u32 unk4;
} Rec;

extern Unk800E53E0 D_800E53E0;
extern Unk800E5390 D_800E5390;
extern Rec *D_800A8B30;
extern s32 D_800A8B34;
extern s32 D_800A8B38_demoPlaying;

/* Attract-demo playback, called each frame by func_80013254 while
 * D_800A8B38_demoPlaying is set (the title's idle timeout starts a demo, mode
 * 0x24). Feeds the next recorded pad word from D_800A8B30 (at most 0xE0F
 * frames) into the controller buffer D_800E53E0. Returns an exit reason for
 * Game_Transition_8005D130: 0x22 when a real button is pressed, 0x20 when the recording
 * ends, else 0. */
s32 Demo_NextInput_80013120(void) {
    u32 idx;
    s32 *p;
    u32 b;
    s32 nb;
    s32 n;
    Unk800E5390 *pad;

    idx = (D_800E53E0.unk170 + 1) % 40;
    p = &D_800E53E0.unk0[idx];
    n = D_800A8B34;
    pad = &D_800E5390;
    if (pad->unk0 != 0xFF && (~((pad->unk2 << 8) | pad->unk3) & 0x9F0)) {
        D_800A8B38_demoPlaying = 0;
        D_800A8B34 = 0;
        return 0x22;
    }
    if (D_800A8B30[n].unk4 == 0) {
end:
        D_800A8B38_demoPlaying = 0;
        D_800A8B34 = 0;
        return 0x20;
    }
    *p = D_800A8B30[n].unk0;
    *(u16 *)&pad->unk2 = D_800A8B30[n].unk4;
    b = D_800A8B30[n].unk4;
    nb = ~(((b & 0xFF) << 8) | (b >> 8));
    D_800E53E0.unk160 = D_800E53E0.unk158 ^ nb;
    D_800E53E0.unk158 = nb;
    D_800E53E0.unkA4[idx] = 0;
    D_800E53E0.unk170 = idx;
    if (n >= 0xE0F) {
        goto end;
    }
    D_800A8B34 = n + 1;
    return 0;
}
