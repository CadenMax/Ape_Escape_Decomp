#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec3s;

extern u8 D_80142A64_shatterChunks[];

extern void *func_800A3820(void *dst, s32 c, s32 n);
extern void Effect_SpawnChunks_80070310(Vec3s *v, u8 *arg1);
extern void Sound_FreeLoopSlot_800881F8(s32 arg0);
extern void Obj_PlaySE_80055424(Zako *arg0, s32 arg1);

void ZakoAI_Type1C_Shatter_801404FC(Zako *arg0) {
    Vec3s sp10;
    Vec3s sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.x = arg0->posX;
    sp18.y = arg0->posY;
    sp18.z = arg0->posZ;
    sp10 = sp18;
    Effect_SpawnChunks_80070310(&sp10, D_80142A64_shatterChunks);
    Sound_FreeLoopSlot_800881F8(arg0->loopSE);
    Obj_PlaySE_80055424(arg0, 0x4D);
}
