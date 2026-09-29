#include "ctx.h"

typedef struct Unk800AFB10 {
    s32 (*unk0)(void);
    s32 unk4;
} Unk800AFB10;

typedef struct Unk800EC410 {
    u8 pad0[0x8128];
    u16 unk8128;
    u8 pad812A[4];
    u16 unk812E;
    u8 pad8130[4];
    u16 unk8134;
} Unk800EC410;

extern Unk800AFB10 D_800AFB10_modeTable[];
extern Unk800EC410 D_800EC410;

extern void func_800143D0(void);
extern void func_8002EE10(s32);
extern void func_8005CD70(void);
extern void Cd_ReadFile_800112E4(s32, s32);
extern void func_8001256C(s32);
extern void Load_StartTable_80011104(s32, u16);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void func_8002E540(s32);

/* The game's top-level loop, jumped to from the crt0 entry. The current game
 * mode is D_800EC410+0x8128 (starts at 0). For each mode, D_800AFB10_modeTable
 * gives { handler, file id }: a file id >= 0 is a KKIIDDZZ module, read to the
 * overlay slot 0x80136000 before the handler runs. Handlers set the next mode
 * and return. Full mode list: docs/game-modes.md. */
s32 Game_Main_8005BDE0(void) {
    s32 unused[2];
    s32 temp;

    func_800143D0();
    func_8002EE10(1);
    func_8005CD70();
    D_800EC410.unk8128 = 0;
    do {
        temp = D_800AFB10_modeTable[D_800EC410.unk8128].unk4;
        if (temp >= 0) {
            Cd_ReadFile_800112E4(temp, 0x80136000);
            func_8001256C(0);
        }
        if (D_800EC410.unk8128 == 0xD) {
            if ((D_800EC410.unk8134 == 0x15) || (D_800EC410.unk8134 == 0x1E)) {
                D_800EC410.unk812E = 0x5B;
            } else {
                D_800EC410.unk812E = 0x58;
            }
            Load_StartTable_80011104(1, D_800EC410.unk812E);
            while (Load_Poll_800116C0() == 0) {
                Cd_Manage_800125B8();
                func_8002E540(2);
            }
        }
        if (D_800AFB10_modeTable[D_800EC410.unk8128].unk0() < 0) {
            return 0;
        }
        Cd_Manage_800125B8();
    } while (1);
}
