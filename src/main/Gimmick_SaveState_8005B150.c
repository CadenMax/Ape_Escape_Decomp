#include "ctx.h"

typedef struct {
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
} Data;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    Data d;
} Entry;

typedef struct {
    u8 pad0[0x12E];
    u16 unk812E;
} GameState;

extern Entry D_800B90F0_gimmickSaves[64];
extern GameState D_800F4410_gameHi;

s32 Gimmick_SaveState_8005B150(s16 id, Data *src) {
    s32 i;

    for (i = 0; i < 64; i++) {
        if (D_800B90F0_gimmickSaves[i].unk0 < 0) {
            D_800B90F0_gimmickSaves[i].unk0 = 1;
            D_800B90F0_gimmickSaves[i].unk2 = D_800F4410_gameHi.unk812E;
            D_800B90F0_gimmickSaves[i].unk4 = id;
            D_800B90F0_gimmickSaves[i].d = *src;
            switch (D_800B90F0_gimmickSaves[i].d.unk6) {
            case 2:
            case 3:
            case 5:
            case 7:
            case 9:
            case 12:
            case 13:
            case 23:
            case 32:
            case 33:
            case 34:
            case 35:
                D_800B90F0_gimmickSaves[i].d.unk10 = D_800B90F0_gimmickSaves[i].d.unk8;
                break;
            case 24:
                D_800B90F0_gimmickSaves[i].d.unk10 = D_800B90F0_gimmickSaves[i].d.unkE | (D_800B90F0_gimmickSaves[i].d.unk8 << 8);
                break;
            case 6:
                if (D_800B90F0_gimmickSaves[i].d.unk8 == 3)
                    D_800B90F0_gimmickSaves[i].d.unk10 = 1;
                else
                    D_800B90F0_gimmickSaves[i].d.unk10 = 0;
                break;
            case 10:
            case 41:
            case 46:
            case 48:
                if (D_800B90F0_gimmickSaves[i].d.unk8 != 0)
                    D_800B90F0_gimmickSaves[i].d.unk1A = 1;
                else
                    D_800B90F0_gimmickSaves[i].d.unk1A = 0;
                break;
            case 42:
            case 45:
            case 47:
                if (D_800B90F0_gimmickSaves[i].d.unk8 != 0)
                    D_800B90F0_gimmickSaves[i].d.unk1A = 2;
                else
                    D_800B90F0_gimmickSaves[i].d.unk1A = 0;
                break;
            case 39:
                if (D_800B90F0_gimmickSaves[i].d.unk8 != 4)
                    D_800B90F0_gimmickSaves[i].d.unk1A = 1;
                else
                    D_800B90F0_gimmickSaves[i].d.unk1A = 4;
                break;
            case 50:
                switch (D_800B90F0_gimmickSaves[i].d.unk8) {
                case 0:
                    D_800B90F0_gimmickSaves[i].d.unkE = 0;
                    break;
                case 1:
                case 2:
                case 3:
                    D_800B90F0_gimmickSaves[i].d.unkE = 2;
                    break;
                case 4:
                case 5:
                    D_800B90F0_gimmickSaves[i].d.unkE = 5;
                    break;
                }
                break;
            case 37:
                D_800B90F0_gimmickSaves[i].d.unkE = D_800B90F0_gimmickSaves[i].d.unk8;
                break;
            }
            return 0;
        }
    }
    return -1;
}
