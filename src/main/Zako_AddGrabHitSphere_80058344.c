#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct80058344;

extern void Zako_AddHitSphere_8005815C(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5, s32 arg6);

// // Zako_AddHitSphere(obj, arg2, point arg1, attack 0xB00, 0x200): attack 0xB00 makes Player_HandleContact grab Spike (player mode 7)
void Zako_AddGrabHitSphere_80058344(s32 arg0, Struct80058344 *arg1, s16 arg2) {
    Zako_AddHitSphere_8005815C(arg0, arg2, arg1->unk0, arg1->unk2, arg1->unk4, 0xB00, 0x200);
}
