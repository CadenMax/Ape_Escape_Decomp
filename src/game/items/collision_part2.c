// collision_part2.c: the second part of collision.c: collecting an item, 0x80078A78-0x80078CFC,
// Item_Collect. The link layout shows one original file from Ground_CountQuery at 0x80071D80 to
// Collision_ShapeFilter (0x80071D80-0x80079B68; nop padding on both sides: 1 word after MessageObj_DrawAll,
// 2 before Transition_Update at 0x80079B70, no boundary in between; its rodata
// D_800A5E00_strCollisionSetError .. starts on a 16-byte boundary and ends in 12 bytes of padding before
// D_800A5FB0, and its data D_800B2190_collisionProbes .. and bss D_800BBE60_collisionNodes .. start on
// 16-byte boundaries); it is split in four only because no single compiler setting of this build reproduces
// all of it: Collision_Update, several shape tests and Collision_FindObjUnder need -mhard-float (the
// loop-invariant hoisting pin), Item_Collect needs the first scheduling pass off (-fno-schedule-insns) and
// Collision_QuerySurface the default register count. All four parts use GNU as. This part builds with 2.8.1
// -O2 -G0 -fno-schedule-insns.
#include "ctx.h"
#include "hud.h"
#include "game.h"
#include "gadget.h"

extern Game D_800EC410_game;
extern Gadgets D_800F51E0_gadgets;
extern HudPanels D_800F4E70_hudPanels;

extern void Sound_PlaySE_800878D0(s32);
extern void Player_AddCookies_8005E7C4(s32);
extern void Hud_ShowLivesPanel_800956E0(s32, s32);
extern void StageClock_AddFreeze_8005DDA8(s32);
extern void Hud_ShowChipCounter_800959A0(s32);
extern void Save_AddRoomCoin_80084A34(s32);

void Item_Collect_80078A78(s16 type) {
    s32 snd;
    s32 n;
    s32 k;
    s32 ammo;

    snd = type;
    if (snd == 4) {
        snd = 0xE;
    } else if (snd == 2) {
        snd = 0xD;
    } else {
        snd = 0x7A;
    }

    Sound_PlaySE_800878D0(snd);

    switch (type) {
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

            if (type == 3) {
                k = 1;
            }

            StageClock_AddFreeze_8005DDA8(k);
        } else {
            n = D_800EC410_game.energyChips;
            k = 1;

            if (type == 5) {
                k = 5;
            }

            n += k;
            D_800F4E70_hudPanels.chipPending = k;
            D_800F4E70_hudPanels.chipTickDelay = 3;

            if (n >= 100) {
                D_800EC410_game.lives++;
                n -= 100;

                if (D_800EC410_game.lives > 100) {
                    D_800EC410_game.lives = 100;
                }

                Sound_PlaySE_800878D0(0xD);
                Hud_ShowLivesPanel_800956E0(0, 1);
            }

            D_800EC410_game.energyChips = n;
            Hud_ShowChipCounter_800959A0(0);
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
        ammo = D_800F51E0_gadgets.slingAmmoFlash;
        if (ammo < D_800EC410_game.slingFlashMax) {
            ammo++;
        }

        D_800F51E0_gadgets.slingAmmoFlash = ammo;
        break;
    case 7:
        ammo = D_800F51E0_gadgets.slingAmmoGuided;
        if (ammo < D_800EC410_game.slingGuidedMax) {
            ammo++;
        }

        D_800F51E0_gadgets.slingAmmoGuided = ammo;
        break;
    }
}
