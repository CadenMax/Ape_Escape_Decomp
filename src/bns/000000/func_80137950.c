#include "ctx.h"

typedef struct Unk800B4E24Entry {
    u32 *unk00;
    s32 unk04[7];
} Unk800B4E24Entry;

typedef struct SubStruct {
    s32 unk00[23];
    s32 unk5C;
    s32 unk60[4102];
} SubStruct;

typedef struct Unk800EC410 {
    s32 unk00[3];
    s32 unkC;
    SubStruct unk10[2];
    s32 unk8100[98];
    s32 unk8288;
} Unk800EC410;

typedef struct Unk800EC060 {
    s32 unk00[9];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Unk800EC060;

extern Unk800B4E24Entry *D_800B4E24;
extern Unk800EC410 D_800EC410;
extern Unk800EC060 D_800EC060;
extern s32 D_8013C4FC;
extern s32 D_8013C218;
extern s32 D_8013C524;
extern s32 D_8013C510;
extern s32 D_8013C514;

extern void Mem_Sfree_8008C144();
extern void func_8002FB10(s32);
extern void func_80026A70(void);
extern s32 func_800240AC(s32, s32, s32);
extern void func_80139E2C(void);
extern void func_8005BC30(void);
extern void func_8005D00C(void);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);

void func_80137950(s32 arg0, u8 *arg1) {
    s32 i;
    Unk800B4E24Entry *e;
    u32 *p;

    if (arg1 != 0) {
        i = D_800EC410.unk8288 - 1;
        if (i >= 0) {
            e = (Unk800B4E24Entry *)((i * sizeof(Unk800B4E24Entry)) + (u32)D_800B4E24);
            do {
                p = e->unk00;
                e--;
                *p = (*p & 0xFFF0FFFF) | (arg1[i] << 16);
                i--;
            } while (i >= 0);
        }
        Mem_Sfree_8008C144(arg1);
    }
    func_8002FB10(D_8013C4FC);
    func_80026A70();
    while (func_800240AC(9, 0, 0) == 0) {
    }
    func_80139E2C();
    Mem_Sfree_8008C144(D_8013C218);
    func_8005BC30();
    func_8005D00C();
    func_800286EC(0);
    func_8002E540(D_8013C524);
    func_80028F1C(&D_800EC410.unk10[D_800EC410.unkC].unk5C);
    func_80028D50(&D_800EC410.unk10[D_800EC410.unkC]);
    D_800EC060.unk24 = D_8013C510;
    D_800EC060.unk28 = D_8013C514;
    D_800EC060.unk2C = (D_8013C514 * 4) + 0x400;
}
