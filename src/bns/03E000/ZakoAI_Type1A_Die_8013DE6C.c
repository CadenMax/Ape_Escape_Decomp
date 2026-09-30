#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct8;

extern void func_800A3820(void *, s32, s32);
extern void Effect_SpawnChunks_80070310(Struct8 *, void *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_DropItems_8005218C(Zako *);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern u8 D_80141254_type1ADeathChunks[];

void ZakoAI_Type1A_Die_8013DE6C(Zako *arg0) {
    Struct8 sp10;
    Struct8 sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.unk0 = arg0->posX;
    sp18.unk2 = arg0->posY;
    sp18.unk4 = arg0->posZ;
    sp10 = sp18;
    Effect_SpawnChunks_80070310(&sp10, D_80141254_type1ADeathChunks);
    Obj_PlaySE_80055424(arg0, 0x4D);
    Zako_DropItems_8005218C(arg0);
    Zako_Kill_80051EB8(arg0, 1);
}
