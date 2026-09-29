#include "ctx.h"

typedef struct Obj80140730 {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0x50 - 0x2E];
    u32 unk50;
    u8 pad54[0x80 - 0x54];
    u8 unk80;
} Obj80140730;

typedef struct Ent80140730 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u8 padA[0x24 - 0xA];
    s16 unk24;
} Ent80140730;

extern Ent80140730 *func_800721D0(int);
extern void func_80052600(Obj80140730 *);
extern void func_80052884(Obj80140730 *);
extern void func_8005746C(Obj80140730 *, s16, s16, s16);
extern void Obj_PlaySE_80055424(Obj80140730 *, int);

s32 func_80140730(Obj80140730 *arg0) {
    Ent80140730 *temp;

    if ((arg0->unk50 >> 0x1C) == 0xB) {
        temp = func_800721D0((u16)arg0->unk50 & 0xFFF);
        if ((arg0->unk80 != 1) || ((temp->unk24 & 0xFF00) == 0x800)) {
            func_80052600(arg0);
            func_80052884(arg0);
            return 1;
        }
        func_8005746C(arg0, (s16)(temp->unk0 - arg0->unk24), (s16)(arg0->unk28 - temp->unk4), (s16)(temp->unk8 - arg0->unk2C));
        Obj_PlaySE_80055424(arg0, 0x67);
        return 0;
    }
    return 0;
}
