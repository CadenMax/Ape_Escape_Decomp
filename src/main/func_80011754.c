#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} UnkRect;

typedef struct {
/* 0x0000 */ u8 unk0[0x3FFC];
/* 0x3FFC */ s32 unk3FFC;
/* 0x4000 */ u8 unk4000[0x20];
/* 0x4020 */ s8 unk4020;
/* 0x4021 */ u8 unk4021[0x57];
} UnkEC410Entry;

typedef struct {
/* 0x0000 */ u32 unk0;
/* 0x0004 */ s32 unk4;
/* 0x0008 */ s32 unk8;
/* 0x000C */ s32 unkC;
/* 0x0010 */ u8 unk10[0x18];
/* 0x0028 */ s8 unk28;
/* 0x0029 */ u8 unk29[0x43];
/* 0x006C */ u8 unk6C[0x14];
/* 0x0080 */ UnkEC410Entry unk80[1];
} UnkEC410;

extern UnkEC410 D_800EC410;
extern s16 D_800A8608[];
extern s32 D_800A85EC;

extern void func_80028870(UnkRect *, s32, s32, s32);
extern void func_800286EC(s32);
extern void Cd_ReadFile_800112E4(u16, s32);
extern void func_8001256C(s32);
extern void Tim_LoadList_80068D70(s32);
extern void func_8005D00C(void);
extern void func_80028370(s32);
extern void Load_StartTable_80011104(s32, s16);
extern void func_8005DF78(void);
extern s32 Load_Poll_800116C0(void);
extern void Text_SetPos_8008DE90(s32, s32);
extern void Text_Print_8008DEA8(s32 *);
extern void Cd_Manage_800125B8(void);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);

s32 func_80011754(void) {
    UnkRect sp10;
    UnkEC410Entry *entry;
    s32 i;

    sp10.x = 0;
    sp10.y = 0;
    sp10.w = 0x180;
    sp10.h = 0x100;
    func_80028870(&sp10, 0, 0, 0);
    sp10.x = 0;
    sp10.y = 0x100;
    sp10.w = 0x180;
    sp10.h = 0x100;
    func_80028870(&sp10, 0, 0, 0);
    func_800286EC(0);
    Cd_ReadFile_800112E4(6, 0x80154000);
    func_8001256C(0);
    Tim_LoadList_80068D70(0x80154000);
    func_800286EC(0);
    func_8005D00C();
    func_80028370(1);

    D_800EC410.unk80[0].unk4020 = 1;
    D_800EC410.unk28 = 1;
    D_800EC410.unkC = 0;
    i = 0;
    Load_StartTable_80011104(0, D_800A8608[i]);

    while (1) {
        func_8005DF78();
        if (Load_Poll_800116C0() < 0) {
            i++;
            if (D_800A8608[i] < 0) {
                return 0;
            }
            Load_StartTable_80011104(0, D_800A8608[i]);
        }
        if (D_800EC410.unk0 % 40 >= 0x15U) {
            Text_SetPos_8008DE90(0x6E, 0xB4);
            Text_Print_8008DEA8(&D_800A85EC);
        }
        Cd_Manage_800125B8();
        func_800286EC(0);
        func_8002E540(0);
        D_800EC410.unk0++;
        func_80028F1C(&D_800EC410.unk6C[D_800EC410.unkC * 0x4078]);
        func_80028D50(&D_800EC410.unk10[D_800EC410.unkC * 0x4078]);
        entry = &D_800EC410.unk80[D_800EC410.unkC];
        func_80028CE0(&entry->unk3FFC);
    }
}
