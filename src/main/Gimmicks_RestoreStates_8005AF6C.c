#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[6];
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    u8 pad1C[2];
} Entry;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[2];
} Obj;

typedef struct {
    u8 pad0[0x12E];
    u16 unk812E;
    u8 pad130[0xF8];
    Obj *unk8228;
} GameState;

extern Entry D_800B90F0_gimmickSaves[64];
extern GameState D_800F4410_gameHi;

s32 Gimmicks_RestoreStates_8005AF6C(void) {
    s32 k;
    s32 i;

    for (i = 0; i < 64; i++) {
        if (D_800B90F0_gimmickSaves[i].unk0 >= 0 && D_800B90F0_gimmickSaves[i].unk2 == D_800F4410_gameHi.unk812E) {
            k = D_800B90F0_gimmickSaves[i].unk4;
            switch (D_800B90F0_gimmickSaves[i].unk6) {
            case 2:
            case 3:
            case 9:
            case 12:
            case 13:
            case 23:
                D_800F4410_gameHi.unk8228[k].unkA = D_800B90F0_gimmickSaves[i].unk10;
                break;
            case 24:
                D_800F4410_gameHi.unk8228[k].unk8 = D_800B90F0_gimmickSaves[i].unk10;
                break;
            case 5:
            case 7:
            case 32:
            case 33:
            case 34:
            case 35:
                D_800F4410_gameHi.unk8228[k].unk8 = D_800B90F0_gimmickSaves[i].unk10;
                break;
            case 6:
                D_800F4410_gameHi.unk8228[k].unk14 = D_800B90F0_gimmickSaves[i].unk10;
                break;
            case 10:
            case 39:
            case 41:
            case 42:
            case 45:
            case 46:
            case 47:
            case 48:
                D_800F4410_gameHi.unk8228[k].unk14 = D_800B90F0_gimmickSaves[i].unk1A;
                break;
            case 4:
                D_800F4410_gameHi.unk8228[k].unkC = D_800B90F0_gimmickSaves[i].unk12;
                break;
            case 14:
                D_800F4410_gameHi.unk8228[k].unk8 = D_800B90F0_gimmickSaves[i].unkE;
                D_800F4410_gameHi.unk8228[k].unkE = D_800B90F0_gimmickSaves[i].unk14;
                D_800F4410_gameHi.unk8228[k].unk10 = D_800B90F0_gimmickSaves[i].unk16;
                D_800F4410_gameHi.unk8228[k].unk12 = D_800B90F0_gimmickSaves[i].unk18;
                break;
            case 37:
                D_800F4410_gameHi.unk8228[k].unk8 = D_800B90F0_gimmickSaves[i].unkE;
                D_800F4410_gameHi.unk8228[k].unkC = D_800B90F0_gimmickSaves[i].unk12;
                break;
            case 50:
                D_800F4410_gameHi.unk8228[k].unk8 = D_800B90F0_gimmickSaves[i].unkE;
                break;
            }
            D_800B90F0_gimmickSaves[i].unk0 = -1;
            D_800B90F0_gimmickSaves[i].unk2 = -1;
            D_800B90F0_gimmickSaves[i].unk4 = -1;
        }
    }
    return 0;
}
