#include "ctx.h"

typedef struct {
    s16 type;                           // Mechanism.type
    s16 state;                          // Mechanism.state
    s16 roomObj;                        // Mechanism.roomObj
    s16 unk6;                           // Mechanism.unk6 (field renamed to its offset in the entry)
    s16 unk8;                           // Mechanism.unk8
    s16 unkA;                           // Mechanism.unkA
    s16 unkC;                           // Mechanism.unkC
    s16 unkE;                           // Mechanism.unkE
    s16 unk10;                          // Mechanism.unk10
    s16 unk12;                          // Mechanism.unk12
    s16 unk14;                          // Mechanism.unk14
    s16 count;                          // Mechanism.unk16
} Data;

typedef struct {
    s16 used;                           // -1 = free slot, 1 = in use
    s16 room;                           // room the entry was saved in
    s16 index;                          // spawn entry index
    Data d;
} Entry;

typedef struct {
    u8 pad0[0x12E];
    u16 room;                           // Game.room
} GameState;

extern Entry D_800B90F0_mechanismSaves[64];
extern GameState D_800F4410_gameHi;

s32 Mechanism_SaveState_8005B150(s16 id, Data *src) {
    s32 i;

    for (i = 0; i < 64; i++) {
        if (D_800B90F0_mechanismSaves[i].used < 0) {
            D_800B90F0_mechanismSaves[i].used = 1;
            D_800B90F0_mechanismSaves[i].room = D_800F4410_gameHi.room;
            D_800B90F0_mechanismSaves[i].index = id;
            D_800B90F0_mechanismSaves[i].d = *src;
            switch (D_800B90F0_mechanismSaves[i].d.type) {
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
                D_800B90F0_mechanismSaves[i].d.unkA = D_800B90F0_mechanismSaves[i].d.state;
                break;
            case 24:
                D_800B90F0_mechanismSaves[i].d.unkA = D_800B90F0_mechanismSaves[i].d.unk8 | (D_800B90F0_mechanismSaves[i].d.state << 8);
                break;
            case 6:
                if (D_800B90F0_mechanismSaves[i].d.state == 3)
                    D_800B90F0_mechanismSaves[i].d.unkA = 1;
                else
                    D_800B90F0_mechanismSaves[i].d.unkA = 0;
                break;
            case 10:
            case 41:
            case 46:
            case 48:
                if (D_800B90F0_mechanismSaves[i].d.state != 0)
                    D_800B90F0_mechanismSaves[i].d.unk14 = 1;
                else
                    D_800B90F0_mechanismSaves[i].d.unk14 = 0;
                break;
            case 42:
            case 45:
            case 47:
                if (D_800B90F0_mechanismSaves[i].d.state != 0)
                    D_800B90F0_mechanismSaves[i].d.unk14 = 2;
                else
                    D_800B90F0_mechanismSaves[i].d.unk14 = 0;
                break;
            case 39:
                if (D_800B90F0_mechanismSaves[i].d.state != 4)
                    D_800B90F0_mechanismSaves[i].d.unk14 = 1;
                else
                    D_800B90F0_mechanismSaves[i].d.unk14 = 4;
                break;
            case 50:
                switch (D_800B90F0_mechanismSaves[i].d.state) {
                case 0:
                    D_800B90F0_mechanismSaves[i].d.unk8 = 0;
                    break;
                case 1:
                case 2:
                case 3:
                    D_800B90F0_mechanismSaves[i].d.unk8 = 2;
                    break;
                case 4:
                case 5:
                    D_800B90F0_mechanismSaves[i].d.unk8 = 5;
                    break;
                }
                break;
            case 37:
                D_800B90F0_mechanismSaves[i].d.unk8 = D_800B90F0_mechanismSaves[i].d.state;
                break;
            }

            return 0;
        }
    }

    return -1;
}
