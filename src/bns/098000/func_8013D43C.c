#include "ctx.h"

typedef struct Unk8013D43C {
    u8 unk00[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
} Unk8013D43C;

extern void Effect_Spawn_80069918(int, s16 *);
extern void Obj_PlaySE_80055424(Unk8013D43C *, int);
extern void func_8005815C(Unk8013D43C *, int, s16, s16, s32, s32, s32);
extern void func_80051EB8(Unk8013D43C *, int);
extern void func_8013D3B4(Unk8013D43C *);

void func_8013D43C(Unk8013D43C *arg0) {
    s16 sp[3];

    sp[0] = arg0->unk24;
    sp[1] = arg0->unk28;
    sp[2] = arg0->unk2C;
    Effect_Spawn_80069918(0x102, sp);
    Obj_PlaySE_80055424(arg0, 0x6E);
    func_8005815C(arg0, 0x12C, arg0->unk1C, arg0->unk1E - 0x64, arg0->unk20, 0x201, 0x201);
    func_80051EB8(arg0, 1);
    func_8013D3B4(arg0);
}
