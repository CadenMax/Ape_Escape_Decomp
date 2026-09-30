#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad0[0xA1];
    u8 unkA1;
    u8 unkA2;
} State;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Msg;

extern Game D_800EC410_game;
extern State D_800F51E0_gadgets;
extern Msg D_800F4E70_hudPanels;
extern void Sound_PlaySE_800878D0(s32);
extern void Player_AddCookies_8005E7C4(s32);
extern void Hud_ShowLivesPanel_800956E0(s32, s32);
extern void StageClock_AddFreeze_8005DDA8(s32);
extern void Hud_ShowItemCounter_800959A0(s32);
extern void Save_AddRoomCoin_80084A34(s32);

void Item_Collect_80078A78(s16 arg0) {
    s32 snd;
    s32 n;
    s32 k;
    s32 x;

    snd = arg0;
    if (snd == 4) {
        snd = 0xE;
    } else if (snd == 2) {
        snd = 0xD;
    } else {
        snd = 0x7A;
    }
    Sound_PlaySE_800878D0(snd);
    switch (arg0) {
    case 1:
        Player_AddCookies_8005E7C4(1);
        break;
    case 2:
        D_800EC410_game.lives++;
        if (D_800EC410_game.lives > 100) {
            D_800EC410_game.lives = 100;
        }
        Hud_ShowLivesPanel_800956E0(0, 1);
        break;
    case 3:
    case 5:
        if (D_800EC410_game.gameMode == 19) {
            k = 5;
            if (arg0 == 3) {
                k = 1;
            }
            StageClock_AddFreeze_8005DDA8(k);
        } else {
            n = D_800EC410_game.unk8170;
            k = 1;
            if (arg0 == 5) {
                k = 5;
            }
            n += k;
            D_800F4E70_hudPanels.unk2 = k;
            D_800F4E70_hudPanels.unk3 = 3;
            if (n >= 100) {
                D_800EC410_game.lives++;
                n -= 100;
                if (D_800EC410_game.lives > 100) {
                    D_800EC410_game.lives = 100;
                }
                Sound_PlaySE_800878D0(0xD);
                Hud_ShowLivesPanel_800956E0(0, 1);
            }
            D_800EC410_game.unk8170 = n;
            Hud_ShowItemCounter_800959A0(0);
        }
        break;
    case 4:
        D_800EC410_game.coins++;
        if (D_800EC410_game.coins > 60) {
            D_800EC410_game.coins = 60;
        }
        Save_AddRoomCoin_80084A34(D_800EC410_game.room);
        break;
    case 6:
        x = D_800F51E0_gadgets.unkA1;
        if (x < D_800EC410_game.unk815C) {
            x++;
        }
        D_800F51E0_gadgets.unkA1 = x;
        break;
    case 7:
        x = D_800F51E0_gadgets.unkA2;
        if (x < D_800EC410_game.unk815E) {
            x++;
        }
        D_800F51E0_gadgets.unkA2 = x;
        break;
    }
}
