#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

typedef struct SubB4 {
    s32 x;
    s32 y;
    s32 z;
    s32 unk0C[5];
    s16 unk20;
    s16 unk22;
} SubB4;

typedef struct Actor8013 {
    u8 pad00[0x5C];
    u16 unk5C;
    u8 pad5E[0x74 - 0x5E];
    Vec3s *unk74;
    u8 pad78[0x7F - 0x78];
    u8 unk7F;
    u8 unk80;
    u8 pad81[0x88 - 0x81];
    u16 *unk88;
    u8 pad8C[0xB4 - 0x8C];
    SubB4 *unkB4;
    u8 padB8[0xE0 - 0xB8];
    u32 unkE0;
} Actor8013;

extern u8 D_800E78A5;
extern void func_8005815C(Actor8013 *, s32, s32, s32, s32, s32, s32);
extern void func_8013EC9C(SubB4 *, s32);
extern void func_800590EC(Vec3i *, s32, s32);

void func_8013ECF8(Actor8013 *arg0) {
    Vec3i sp20;
    Vec3s *pos;
    SubB4 *out;
    s32 cur;
    s32 t;

    pos = arg0->unk74;
    out = arg0->unkB4;
    out->x = pos->x;
    out->y = pos->y + 0x19;
    out->z = pos->z;
    if (arg0->unk80 == 2 && !((arg0->unkE0 >> 2) & 1)) {
        t = arg0->unk88[arg0->unk7F * 2];
        cur = arg0->unk5C;
        if (t + 0x10 < cur && cur < t + 0x16) {
            func_8005815C(arg0, 0xC8, pos->x, pos->y, pos->z, 1, 0x203);
        }
    }
    func_8013EC9C(out, 0xB4);
    if (D_800E78A5 >= 2) {
        sp20.x = out->x;
        sp20.y = out->y;
        sp20.z = out->z;
        func_800590EC(&sp20, out->unk20, out->unk22);
    }
}
