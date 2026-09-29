#include "ctx.h"

typedef struct {
    u16 vx;
    s16 vxh;
    u16 vy;
    s16 vyh;
    u16 vz;
    s16 vzh;
    long pad;
} UVec;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Unk4DC0;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Unk4DB8;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x78 - 0x30];
    u8 unk78;
    u8 pad79[0xBC - 0x79];
    VECTOR unkBC;
    u8 padCC[0xF2 - 0xCC];
    u16 unkF2;
    u8 padF4[0x214 - 0xF4];
    s32 unk214;
    s32 unk218;
    u8 pad21C[0x228 - 0x21C];
    s32 unk228;
    u8 pad22C[0x22E - 0x22C];
    u8 unk22E;
    u8 pad22F[0x24B - 0x22F];
    u8 unk24B;
} Unk4DC8;

extern Unk4DC8 *D_800B4DC8_curMonkey;
extern Unk4DB8 *D_800B4DB8;
extern Unk4DC0 *D_800B4DC0;

extern void func_80034F18(u16 arg0, UVec *arg1);
extern s32 func_8003475C(VECTOR *, VECTOR *);
extern s32 Vec_Distance_800346A4(VECTOR *, VECTOR *);

void func_80035494(void) {
    VECTOR sp10;
    VECTOR sp20;

    if (D_800B4DC8_curMonkey->unk78 != 0x1E || (D_800B4DC8_curMonkey->unk24B & 1)) {
        if (D_800B4DC0[D_800B4DC8_curMonkey->unkF2].unk0 & 0x40) {
            D_800B4DC8_curMonkey->unkBC.vx = D_800B4DB8->unk24;
            D_800B4DC8_curMonkey->unkBC.vy = 0;
            D_800B4DC8_curMonkey->unkBC.vz = D_800B4DB8->unk2C;
        } else {
            func_80034F18(D_800B4DC8_curMonkey->unkF2, (UVec *)&sp10);
            D_800B4DC8_curMonkey->unkBC = sp10;
            sp20.vx = D_800B4DC8_curMonkey->unk24;
            sp20.vy = D_800B4DC8_curMonkey->unk28;
            sp20.vz = D_800B4DC8_curMonkey->unk2C;
            if ((D_800B4DC8_curMonkey->unk228 & 2) && D_800B4DC8_curMonkey->unk78 == 9 && D_800B4DC8_curMonkey->unk22E == 1) {
                sp20.vy -= 0xC8;
            }
        }
    }
    D_800B4DC8_curMonkey->unk214 = func_8003475C(&sp20, &D_800B4DC8_curMonkey->unkBC);
    D_800B4DC8_curMonkey->unk218 = Vec_Distance_800346A4(&sp20, &D_800B4DC8_curMonkey->unkBC);
}
