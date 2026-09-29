#include "ctx.h"

typedef struct Unk8013E688 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} Unk8013E688;

typedef struct UnkSub {
    char pad0[0x10];
    u16 unk10;
} UnkSub;

typedef struct UnkObj {
    char pad0[0x50];
    u32 unk50;
    char pad54[0x8];
    u16 unk5C;
    char pad5E[0x21];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    char pad82[0x2];
    u8 unk84;
    char pad85[0x3];
    UnkSub *unk88;
} UnkObj;

extern Unk8013E688 *func_800721D0(int);
extern void func_8006B42C(u16 *);
extern void Obj_PlaySE_80055424(UnkObj *, int);
extern void func_800525C0(UnkObj *, Unk8013E688 *);
extern void func_80052058(UnkObj *, int);

void func_8013E688(UnkObj *arg0) {
    u16 sp10[3];
    Unk8013E688 *temp;

    if ((arg0->unk50 >> 0x1C) == 0xB) {
        temp = func_800721D0((u16) arg0->unk50 & 0xFFF);
        sp10[0] = temp->unk0;
        sp10[1] = temp->unk4;
        sp10[2] = temp->unk8;
        func_8006B42C(sp10);
        Obj_PlaySE_80055424(arg0, 0xB7);
        func_800525C0(arg0, func_800721D0((u16) arg0->unk50 & 0xFFF));
        arg0->unk84 = 0x14;
        if (arg0->unk81 == 0) {
            arg0->unk80 = 6;
            arg0->unk7F = 4;
            arg0->unk5C = arg0->unk88->unk10;
            func_80052058(arg0, 0x78);
            Obj_PlaySE_80055424(arg0, 0xB8);
        } else {
            Obj_PlaySE_80055424(arg0, 0xB6);
        }
    }
}
