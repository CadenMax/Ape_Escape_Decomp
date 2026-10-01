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

void ZakoAI_Type1C_Shatter_801404FC(Zako *z) {
    Vec3s pos;
    Vec3s src;

    func_800A3820(&src, 0, 8);
    src.x = z->posX;
    src.y = z->posY;
    src.z = z->posZ;
    pos = src;
    Effect_SpawnChunks_80070310(&pos, D_80142A64_shatterChunks);
    Sound_FreeLoopSlot_800881F8(z->loopSE);
    Obj_PlaySE_80055424(z, 0x4D);
}
