#include "ctx.h"
#include "game.h"

typedef struct Unk800F4E70 {
    s16 unk0;
    u8 unk2;
    u8 unk3;
} Unk800F4E70;

typedef struct Vec4h {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec4h;

typedef struct Unk800A5AF0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Unk800A5AF0;

extern Unk800F4E70 D_800F4E70_hudPanels;
extern u8 D_800F4E72;
extern Game D_800EC410_game;
extern s8 D_800B02E0[];
extern Unk800A5AF0 D_800A5AF0;
extern s32 D_800F4DE0;

extern void Sound_PlaySE_800878D0(s32);
extern void Hud_DrawDigit_8005F7A0(s32, s32, s32);
extern void func_800A3820(void *, s32, s32);
extern void Model_DrawScreen_800207D4(void *, void *, void *, void *);

// // Counter of Game.unk8170 (Item_Collect items 3/5 add 1/5; 100 gives a life), ticking up one per 3 frames from D_800F4E70_hudPanels.unk2 with SE 0x7A, plus the spinning model D_800F4DE0; returns 1 after 0x5B frames. Hud_DrawItemCounter_80095A04, Pause_Run.
s32 Hud_DrawItemCount_8005FDA0(void) {
    Vec4h sp10;
    Vec4h sp18;
    Vec4h sp20;
    Unk800A5AF0 sp28;
    s32 var_s4;
    s32 sec;
    s32 tens;
    s32 now;
    s32 base;
    s32 var_s3;
    s32 var_s2;

    var_s4 = D_800F4E70_hudPanels.unk0;
    if (D_800F4E70_hudPanels.unk2 != 0) {
        D_800F4E70_hudPanels.unk3--;
        if (D_800F4E70_hudPanels.unk3 == 0) {
            D_800F4E70_hudPanels.unk3 = 3;
            D_800F4E70_hudPanels.unk2--;
            if (D_800F4E70_hudPanels.unk2 != 0) {
                Sound_PlaySE_800878D0(0x7A);
            }
        }
    }

    now = D_800EC410_game.unk8170;
    base = D_800F4E72 - 0x64;
    sec = (now - base) % 100;

    if (var_s4 >= 0x5B) {
        return 1;
    }
    if (var_s4 >= 0x51) {
        var_s3 = 0x1E - ((var_s4 - 0x50) * 4);
        var_s2 = var_s3;
    } else if (var_s4 >= 0xF) {
        var_s3 = 0x1E;
        var_s2 = var_s3;
    } else {
        var_s3 = D_800B02E0[var_s4 + 2];
        var_s2 = D_800B02E0[var_s4];
    }

    tens = sec / 10;
    var_s4++;
    Hud_DrawDigit_8005F7A0(0xA6, var_s3 + 8, tens);
    Hud_DrawDigit_8005F7A0(0xBA, var_s2 + 8, sec - (tens * 10));

    func_800A3820(&sp10, 0, 8);
    sp10.unk0 = 0x96;
    sp10.unk2 = var_s3 + 0x16;
    sp10.unk4 = 0x148;
    func_800A3820(&sp20, 0, 8);
    *(s32 *)0x1F8003C8 = 2;
    sp20.unk2 = D_800EC410_game.frame << 5;
    sp18 = sp20;
    sp28 = D_800A5AF0;
    Model_DrawScreen_800207D4(&D_800F4DE0, &sp10, &sp18, &sp28);
    D_800F4E70_hudPanels.unk0 = var_s4;
    return 0;
}
