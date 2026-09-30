#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct8005838C;

extern void Zako_AddHitSphere_8005815C(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5, s32 arg6);

// // Zako_AddHitSphere(obj, arg2, point arg1, attack 0x800, arg3); callers are dash / slide-until-crash spheres (0x800 is also the only attack that hurts type 0x05, ZakoAI_Type05_CheckHit)
void func_8005838C(s32 arg0, Struct8005838C *arg1, s16 arg2, s16 arg3) {
    Zako_AddHitSphere_8005815C(arg0, arg2, arg1->unk0, arg1->unk2, arg1->unk4, 0x800, arg3);
}
