#include "ctx.h"
#include "monkey.h"

typedef struct UnkB4DC0 {
    s32 unk0;
    u8 pad4[0x14];
} UnkB4DC0;

extern Monkey *D_800B4DC8_curMonkey;
extern UnkB4DC0 *D_800B4DC0_monkeyNodes;

extern s32 Monkey_FindEdge_8003B8A0(s16, s16, s32 *);
extern s32 Monkey_LinkGimmickOpen_800335F0(s32);
extern void Monkey_NodePos_80034F18(u16, VECTOR *);
extern s32 Vec_Distance_800346A4(VECTOR *, VECTOR *);
extern s32 Zako_GetStatusBySpawn_80052C6C(s16);

s32 Monkey_CanTakeLink_80037EAC(s16 from, s32 to) {
    VECTOR nodePos;
    VECTOR pos;
    s32 param;
    s32 flags;

    flags = Monkey_FindEdge_8003B8A0(from, (s16)to, &param);
    if (((flags & 0x40) && Monkey_LinkGimmickOpen_800335F0(param) == 0) ||
        ((flags & 0x80) && Monkey_LinkGimmickOpen_800335F0(param) != 0) ||
        ((flags & 0x400) &&
         (pos.vx = D_800B4DC8_curMonkey->posX,
          pos.vy = D_800B4DC8_curMonkey->posY,
          pos.vz = D_800B4DC8_curMonkey->posZ,
          Monkey_NodePos_80034F18((u16)to, &nodePos),
          param < Vec_Distance_800346A4(&pos, &nodePos)))) {
        return 0;
    }
    if ((flags & 0x1000) && D_800B4DC8_curMonkey->id != param) {
        return 0;
    }
    if ((flags & 0x200000) && D_800B4DC8_curMonkey->alerted != 1) {
        return 0;
    }
    if ((flags & 0x400000) && D_800B4DC8_curMonkey->alerted == 1) {
        return 0;
    }
    if ((flags & 0x40000) && Zako_GetStatusBySpawn_80052C6C((s16)param) == 1) {
        return 0;
    }
    if ((D_800B4DC0_monkeyNodes[to].unk0 & 0x100) && to != D_800B4DC8_curMonkey->goalNode) {
        return 0;
    }
    return 1;
}
