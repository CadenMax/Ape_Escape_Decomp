#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s32 unkC;
    u8 unk10[0x10];
    u8 unk20[0x10];
    u8 unk30[0x10];
    u8 unk40[0x10];
    u8 unk50[8];
    u8 unk58[8];
    u8 unk60[8];
    u8 unk68[8];
    u8 unk70[8];
} Entry;

typedef struct {
    u8 pad0[0x48];
    s32 unk48;
    u8 pad4C[0x180 - 0x4C];
    s16 unk180;
    u16 unk182;
    s32 unk184;
    u8 pad188[0x1C0 - 0x188];
    u8 unk1C0;
    u8 pad1C1[7];
    u8 unk1C8[0x20];
    u8 unk1E8[0x7A0 - 0x1E8];
} Player;

extern s16 D_8013AF7E_state;
extern s16 D_8013AF78_fileListMode;
extern s16 D_8013AF7C_choosingSlot;
extern s16 D_8013AF92_caller;
extern s16 D_8013AF82_yesNoCursor;
extern s16 D_8013AF84_formatDelay;
extern s16 D_8013AF7A_actionCursor;
extern s16 D_8013B010_actionEnabled[];
extern Entry D_8013B238_slotInfo[];
extern Player D_800E1940_cardFile[];
typedef struct { u8 pad[0x7E8]; s32 unk7E8; } PlayerX;


extern s32 MemCard_SlotLastLevel_801399FC(s32);
extern void MemCard_LoadSlotPicture_8013A490(s16, s16);
extern s16 MemCard_SlotCoinCount_801377F8(void *, s32);
extern s16 Save_CompletionScore_8009824C(s16 *);
extern void MemCard_FormatNumber_80137C9C(s32, u8 *);
extern void MemCard_NameEntryInit_8013B570(void);

// Sets the file-screen state D_8013AF7E_state; the message shown for each state is in docs/memory-card.md.
s32 MemCard_SetState_8013784C(s32 state, s32 arg1) {
    s32 i;
    s32 j;
    s16 v;
    Entry *p;
    Player *q;
    u8 t0, t1;

    D_8013AF7E_state = state;
    switch (state) {
    case 1:
        j = 1;
        D_8013AF78_fileListMode = arg1;
        D_8013AF7C_choosingSlot = 0;
        for (i = 4; i >= 0; i--) {
            D_8013B010_actionEnabled[i] = j;
        }
        if (D_8013AF92_caller < 0) {
            D_8013B010_actionEnabled[4] = -1;
            D_8013B010_actionEnabled[3] = -1;
            D_8013B010_actionEnabled[1] = -1;
        } else if (D_8013AF92_caller == 0x23 || arg1 == 2) {
            D_8013B010_actionEnabled[4] = -1;
            D_8013B010_actionEnabled[3] = -1;
            D_8013B010_actionEnabled[2] = -1;
        }
    case 11:
        D_8013AF82_yesNoCursor = 0;
        for (i = 0; i < 4; i++) {
            D_8013B238_slotInfo[i].unk4 = 0xCC;
            D_8013B238_slotInfo[i].unk6 = 0x3C;
            D_8013B238_slotInfo[i].unk0 = 0;
            D_8013B238_slotInfo[i].unkA = -1;
            if (D_800E1940_cardFile[i].unk180 >= 0) {
                D_8013B238_slotInfo[i].unkA = MemCard_SlotLastLevel_801399FC(i);
                MemCard_LoadSlotPicture_8013A490(i, D_800E1940_cardFile[i].unk180);
            }
            for (j = 0; j < 25; j++) {
                D_8013B238_slotInfo[i].unk0 += D_800E1940_cardFile[i].unk1C8[j];
            }
            D_8013B238_slotInfo[i].unk2 = MemCard_SlotCoinCount_801377F8(D_800E1940_cardFile[i].unk1E8, ((PlayerX *)&D_800E1940_cardFile[i])->unk7E8);
            v = Save_CompletionScore_8009824C(&D_800E1940_cardFile[i].unk180);
            D_8013B238_slotInfo[i].unk8 = v;
            if (v == 1000) {
                D_8013B238_slotInfo[i].unk70[0] = 0x6B;
                D_8013B238_slotInfo[i].unk70[1] = 0x6A;
                D_8013B238_slotInfo[i].unk70[2] = 0x6A;
                D_8013B238_slotInfo[i].unk70[3] = 0xBC;
                D_8013B238_slotInfo[i].unk70[4] = 0;
            } else {
                MemCard_FormatNumber_80137C9C(v, D_8013B238_slotInfo[i].unk70);
                if (D_8013B238_slotInfo[i].unk70[0] == 0xEF && D_8013B238_slotInfo[i].unk70[1] == D_8013B238_slotInfo[i].unk70[0]) {
                    D_8013B238_slotInfo[i].unk70[1] = 0x6A;
                }
                { u8 t = D_8013B238_slotInfo[i].unk70[2];
                D_8013B238_slotInfo[i].unk70[2] = 0xAC;
                D_8013B238_slotInfo[i].unk70[4] = 0xBC;
                D_8013B238_slotInfo[i].unk70[5] = 0;
                D_8013B238_slotInfo[i].unk70[3] = t; }
            }
            MemCard_FormatNumber_80137C9C(D_8013B238_slotInfo[i].unk0, D_8013B238_slotInfo[i].unk50);
            MemCard_FormatNumber_80137C9C(D_8013B238_slotInfo[i].unk4, D_8013B238_slotInfo[i].unk60);
            MemCard_FormatNumber_80137C9C(D_8013B238_slotInfo[i].unk2, D_8013B238_slotInfo[i].unk58);
            MemCard_FormatNumber_80137C9C(D_8013B238_slotInfo[i].unk6, D_8013B238_slotInfo[i].unk68);
            MemCard_FormatNumber_80137C9C(D_8013B238_slotInfo[i].unk0, D_8013B238_slotInfo[i].unk10);
            D_8013B238_slotInfo[i].unk10[3] = 0x8D;
            if (D_800E1940_cardFile[i].unk1C0 != 0) {
                D_8013B238_slotInfo[i].unk10[4] = D_8013B238_slotInfo[i].unk60[0];
                D_8013B238_slotInfo[i].unk10[5] = D_8013B238_slotInfo[i].unk60[1];
                D_8013B238_slotInfo[i].unk10[6] = D_8013B238_slotInfo[i].unk60[2];
            } else {
                D_8013B238_slotInfo[i].unk10[4] = 0x7F;
                D_8013B238_slotInfo[i].unk10[5] = 0x7F;
                D_8013B238_slotInfo[i].unk10[6] = 0x7F;
            }
            D_8013B238_slotInfo[i].unk10[7] = 0;
            MemCard_FormatNumber_80137C9C(D_8013B238_slotInfo[i].unk2, D_8013B238_slotInfo[i].unk20);
            D_8013B238_slotInfo[i].unk20[3] = 0x8D;
            if (D_800E1940_cardFile[i].unk1C0 != 0) {
                D_8013B238_slotInfo[i].unk20[4] = D_8013B238_slotInfo[i].unk68[0];
                D_8013B238_slotInfo[i].unk20[5] = D_8013B238_slotInfo[i].unk68[1];
                D_8013B238_slotInfo[i].unk20[6] = D_8013B238_slotInfo[i].unk68[2];
            } else {
                D_8013B238_slotInfo[i].unk20[4] = 0x7F;
                D_8013B238_slotInfo[i].unk20[5] = 0x7F;
                D_8013B238_slotInfo[i].unk20[6] = 0x7F;
            }
            D_8013B238_slotInfo[i].unk20[7] = 0;
            D_8013B238_slotInfo[i].unk30[0] = 0x8C;
            MemCard_FormatNumber_80137C9C(D_800E1940_cardFile[i].unk182 >> 8, &D_8013B238_slotInfo[i].unk30[1]);
            D_8013B238_slotInfo[i].unk30[1] = D_8013B238_slotInfo[i].unk30[2];
            D_8013B238_slotInfo[i].unk30[2] = D_8013B238_slotInfo[i].unk30[3];
            D_8013B238_slotInfo[i].unk30[3] = 0;
            D_8013B238_slotInfo[i].unk40[0] = 0x8C;
            MemCard_FormatNumber_80137C9C((D_800E1940_cardFile[i].unk182 - 1) & 0xFF, &D_8013B238_slotInfo[i].unk40[1]);
            D_8013B238_slotInfo[i].unk40[1] = D_8013B238_slotInfo[i].unk40[2];
            D_8013B238_slotInfo[i].unk40[2] = D_8013B238_slotInfo[i].unk40[3];
            D_8013B238_slotInfo[i].unk40[3] = 0;
            D_8013B238_slotInfo[i].unkC = D_800E1940_cardFile[i].unk184;
        }
        D_8013AF7A_actionCursor = 0;
        break;
    case 4:
    case 5:
    case 7:
    case 13:
    case 16:
        D_8013AF82_yesNoCursor = 1;
        break;
    case 10:
        D_8013AF84_formatDelay = 0;
        break;
    case 15:
        MemCard_NameEntryInit_8013B570();
        break;
    case 0: case 2: case 3: case 6: case 8: case 9: case 12: case 14:
    case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24:
    case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32:
    case 33: case 34: case 35: case 36: case 37: case 38: case 39: case 40:
    case 41: case 42: case 43: case 44: case 45:
        break;
    }
    return 0;
}
