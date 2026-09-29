#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct UnkB4DC8 {
    u8 pad0[0x60];
    Vec3s unk60;
    u8 pad66[0x100 - 0x66];
    s32 unk100;
    s32 unk104;
    s32 unk108;
    s32 pad10C;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s32 pad11C;
    s16 unk120;
    s16 unk122;
} UnkB4DC8;

extern UnkB4DC8 *D_800B4DC8_curMonkey;

extern s32 func_80030200(Vec3s *src, Vec3s *dst);

void func_8003C588(void) {
    UnkB4DC8 *p = D_800B4DC8_curMonkey;

    p->unk60.x = p->unk100 + (p->unk110 - p->unk100) * (p->unk122 - p->unk120) / p->unk122;
    p->unk60.y = p->unk104 + (p->unk114 - p->unk104) * (p->unk122 - p->unk120) / p->unk122;
    p->unk60.z = p->unk108 + (p->unk118 - p->unk108) * (p->unk122 - p->unk120) / p->unk122;
    func_80030200(&p->unk60, &p->unk60);
    D_800B4DC8_curMonkey->unk120--;
}
