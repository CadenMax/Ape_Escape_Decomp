#include "ctx.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct Elem {
    u8 unk00[0x18];
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C[0x5C - 0x1C];
    u8 unk5C[0x70 - 0x5C];
    u8 unk70[0x4078 - 0x70];
} Elem;

typedef struct Main {
    s32 unk00;
    u8 unk04[8];
    s32 unk0C;
    Elem elems[2];
    u8 unk8100[0x28];
    s16 unk8128;
    u8 pad812A[0x40];
    s16 unk816A;
    u8 pad816C[0x82C2 - 0x816C];
    u16 unk82C2;
} Main;

extern Main D_800EC410;
extern Unk8 D_80136A80;
extern s32 D_80136B40_sightStage;
extern s32 D_80136B4C_page;
extern s32 D_80136B50_menuRow;

extern void func_8005D00C(void);
extern void func_80028370(s32);
extern void func_80013254(s32);
extern void func_8005DF78(void);
extern void func_8008C470(void);
extern s32 SoundTest_Update_801361BC(void);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void func_80028870(void *, s32, s32, s32);

/* Sound Test debug menu (KKIIDDZZ.BNS module 0x00B800); see
 * docs/sound-test.md. Clears the screen (ResetGraph / ClearImage / DrawSync),
 * runs SoundTest_Update each frame until it returns < 0, then sets the next
 * game mode D_800EC410+0x8128 to 3. */
s32 SoundTest_Main_80136000(void) {
    Unk8 sp10;
    s32 idx;

    sp10 = D_80136A80;
    func_8005D00C();
    func_80028370(1);
    func_80028870(&sp10, 0, 0, 0);
    func_800286EC(0);
    D_800EC410.elems[1].unk18 = 1;
    D_800EC410.elems[0].unk18 = 1;
    D_80136B40_sightStage = 0;
    D_800EC410.unk0C = 0;
    D_80136B4C_page = 0;
    D_80136B50_menuRow = 0;
    D_800EC410.unk82C2 |= 2;
    while (1) {
        func_80013254(2);
        func_8005DF78();
        func_8008C470();
        if (SoundTest_Update_801361BC() < 0) {
            break;
        }
        func_800286EC(0);
        func_8002E540(0);
        idx = D_800EC410.unk0C;
        D_800EC410.unk00 = D_800EC410.unk00 + 1;
        func_80028F1C(D_800EC410.elems[idx].unk5C);
        func_80028D50(&D_800EC410.elems[D_800EC410.unk0C]);
        func_80028CE0(&D_800EC410.elems[D_800EC410.unk0C].unk70[0x3FFC]);
    }
    D_800EC410.unk8128 = 3;
    return 0;
}
