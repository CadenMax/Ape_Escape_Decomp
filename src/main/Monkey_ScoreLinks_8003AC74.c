#include "ctx.h"
#include "monkey.h"

typedef struct UnkB4DC0 {
    u32 unk0;
    u8 pad4[0xB - 0x4];
    u8 unkB;
    u8 padC[0x18 - 0xC];
} UnkB4DC0;

// the chase target: only its position is read here
typedef struct Struct800B4DB8 {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Struct800B4DB8;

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

extern UnkB4DC0 *D_800B4DC0_monkeyNodes;
extern Monkey *D_800B4DC8_curMonkey;
extern Struct800B4DB8 *D_800B4DB8_monkeyTarget;

extern s32 Monkey_NodeLink_8003388C(s16, s16);
extern void Monkey_NodePos_80034F18(u16, Vec3i *);
extern s16 Vec_DotXZ_800348EC(Vec3s *, Vec3s *);

void Monkey_ScoreLinks_8003AC74(s16 node) {
    Vec3i pos;
    Vec3s toTarget;
    Vec3s toLink;
    s32 i;

    toTarget.x = D_800B4DB8_monkeyTarget->unk24 - D_800B4DC8_curMonkey->posX;
    toTarget.y = D_800B4DB8_monkeyTarget->unk28 - D_800B4DC8_curMonkey->posY;
    toTarget.z = D_800B4DB8_monkeyTarget->unk2C - D_800B4DC8_curMonkey->posZ;
    for (i = 0; i < D_800B4DC0_monkeyNodes[node].unkB; i++) {
        Monkey_NodePos_80034F18(Monkey_NodeLink_8003388C(node, i), &pos);
        toLink.x = pos.x - D_800B4DC8_curMonkey->posX;
        toLink.y = pos.y - D_800B4DC8_curMonkey->posY;
        toLink.z = pos.z - D_800B4DC8_curMonkey->posZ;
        D_800B4DC8_curMonkey->nodeScore[i] = Vec_DotXZ_800348EC(&toTarget, &toLink);
    }
}
