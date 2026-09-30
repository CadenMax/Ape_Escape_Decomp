#include "ctx.h"
#include "zako.h"

typedef struct StructG StructG;

typedef struct StructB {
    u8 unk0[0x10];
    StructG *unk10;
    u8 unk14[0xC];
    u8 unk20;
    u8 unk21[0xFF];
} StructB;

extern void func_80051E54(Zako *);
extern StructB *func_800721D0(s32 arg0);
extern void func_8005242C(Zako *, StructB *);
extern s32 func_800525C0(Zako *, StructB *);

void func_80052600(Zako *arg0) {
    StructB *temp;

    temp = func_800721D0((u16)arg0->contact & 0xFFF);
    func_8005242C(arg0, temp);
    if (func_800525C0(arg0, temp) != 0) {
        func_80051E54(arg0);
    }
}
