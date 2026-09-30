#include "ctx.h"
#include "game.h"

typedef struct {
    u16 unk0;
    u8  pad2[0x14];
    u8  unk16;
    u8  pad17[9];
} Unk509ECEntry;

typedef struct {
    s32 unk0;
    Unk509ECEntry *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
} Unk800E7890;

extern Unk800E7890 D_800E7890_zakoCtl;
extern Game D_800EC410_game;
extern s32 D_800B8DC0_zakoRoomKills[];
extern s32 D_800A5040;

extern s32 Level_FirstRoom_8009772C(s32);
extern void func_800A3800(s32 *);
extern s32 Zako_IsNotPlacedType_800505A0(s32);
extern void Zako_UnmarkParentKills_80054A28(s32 *);

void Zako_SaveRoomKills_800509EC(void) {
    s32 sp10;
    Unk509ECEntry *base;
    s32 i;
    s32 idx;
    s32 tmp;

    base = D_800E7890_zakoCtl.unk4;
    if (D_800EC410_game.level == 0x20) {
        D_800EC410_game.zakoKills = 0;
        return;
    }
    if (D_800E7890_zakoCtl.unkC != 0) {
        idx = D_800EC410_game.room - Level_FirstRoom_8009772C(D_800EC410_game.level);
        if (idx >= 8) {
            func_800A3800(&D_800A5040);
            idx = 0;
        }
        sp10 = 0;
        if (D_800E7890_zakoCtl.unkC > 0) {
            for (i = D_800E7890_zakoCtl.unkC - 1; i >= 0; i--) {
                if (Zako_IsNotPlacedType_800505A0(base[i].unk0) == 0) {
                    tmp = sp10 * 2;
                    sp10 = tmp;
                    if (base[i].unk16 == 0) {
                        sp10 = tmp | 1;
                    }
                }
            }
        }
        Zako_UnmarkParentKills_80054A28(&sp10);
        D_800B8DC0_zakoRoomKills[idx] = sp10;
    }
}
