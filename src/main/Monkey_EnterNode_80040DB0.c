#include "ctx.h"
#include "monkey.h"

typedef struct UnkB4DC0 {
    u32 unk0;
    u8 pad4[0xC];
    s16 unk10;
    u8 pad12[6];
} UnkB4DC0;

extern UnkB4DC0 *D_800B4DC0_monkeyNodes;
extern Monkey *D_800B4DC8_curMonkey;

extern void Monkey_QueueVoice_80033764(s32, s32);
extern void Zako_SignalBySpawn_80052CC0(s16, s32);
extern void Gimmick_Signal_8005B8A0(s32, s16, s32);
extern void Monkey_NodeAttachment_80034B94(s16, s16 *, s16 *, s16 *);
extern void Monkey_SetAction_80033240(s32);
extern void Monkey_StartNodeAnim_80035938(s16);
extern s32 func_80033A0C(void);
extern s32 Obj_ContactKind_80039304(Monkey *);
extern void func_80036404(void);
extern s32 Zako_GetStatusBySpawn_80052C6C(s16);

s32 Monkey_EnterNode_80040DB0(s16 arg0) {
    s16 sp10;
    s16 sp12;
    s16 sp14;
    s16 ret;
    Monkey *m;
    Monkey *m2;
    u16 t;
    u8 save;
    u16 cur;

    ret = 0;
    m = D_800B4DC8_curMonkey;
    if (m->state != 4) {
        return 0;
    }
    if (D_800B4DC0_monkeyNodes[(s16)arg0].unk0 & 0x20) {
        m->flags.w |= 0x04000000;
    } else {
        m->flags.w &= ~0x04000000;
    }
    m2 = D_800B4DC8_curMonkey;
    m2->flags.w &= ~0x00400000;
    if (m2->alerted == 1 && (D_800B4DC0_monkeyNodes[(s16)arg0].unk0 & 0x1000)) {
        m2->moveTime = 0;
        m2->moveLen = 0x1E;
        m2->unk24C |= 1;
        Monkey_QueueVoice_80033764(0x27, 0);
    }
    if (D_800B4DC0_monkeyNodes[(s16)arg0].unk0 & 0x4000) {
        Zako_SignalBySpawn_80052CC0(D_800B4DC0_monkeyNodes[(s16)arg0].unk10, 1);
    }
    if (D_800B4DC0_monkeyNodes[(s16)arg0].unk0 & 0x800) {
        Gimmick_Signal_8005B8A0(0, D_800B4DC0_monkeyNodes[(s16)arg0].unk10, 0);
    }
    if (D_800B4DC0_monkeyNodes[(s16)arg0].unk0 & 0x20000) {
        Gimmick_Signal_8005B8A0(1, D_800B4DC0_monkeyNodes[(s16)arg0].unk10, 0);
    }
    if (D_800B4DC0_monkeyNodes[(s16)arg0].unk0 & 0x40000) {
        Gimmick_Signal_8005B8A0(2, D_800B4DC0_monkeyNodes[(s16)arg0].unk10, 0);
    }
    if (D_800B4DC0_monkeyNodes[(s16)arg0].unk0 & 0x400) {
        Monkey_NodeAttachment_80034B94(arg0, &sp10, &sp12, &sp14);
        Monkey_SetAction_80033240(0x29);
        ret = 1;
    }
    if (D_800B4DC8_curMonkey->alerted == 0 && (D_800B4DC0_monkeyNodes[(s16)arg0].unk0 & 0x80000)) {
        Monkey_StartNodeAnim_80035938(arg0);
        ret = 1;
    }
    if (D_800B4DC0_monkeyNodes[(s16)arg0].unk0 & 4) {
        t = D_800B4DC0_monkeyNodes[(s16)arg0].unk10;
        save = D_800B4DC8_curMonkey->alerted;
        if (D_800B4DC0_monkeyNodes[(s16)arg0].unk10 < 0) {
            t = 0;
        }
        D_800B4DC8_curMonkey->nodeWait = t;
        D_800B4DC8_curMonkey->flags.w |= 0x400000;
        Monkey_SetAction_80033240(0x42);
        ret = 1;
        D_800B4DC8_curMonkey->alerted = save;
    } else {
        if (D_800B4DC0_monkeyNodes[(s16)arg0].unk0 & 8) {
            if (func_80033A0C()) {
                cur = D_800B4DC8_curMonkey->hitKind;
                if (cur == Obj_ContactKind_80039304(D_800B4DC8_curMonkey)) {
                    Monkey_SetAction_80033240(0x26);
                } else {
                    Monkey_SetAction_80033240(0x16);
                }
                ret = 1;
                D_800B4DC8_curMonkey->flags.w |= 0x400000;
                D_800B4DC8_curMonkey->alerted = 0;
                goto end;
            }
            if ((D_800B4DC0_monkeyNodes[(s16)arg0].unk0 & 8) && D_800B4DC0_monkeyNodes[(s16)arg0].unk10 < D_800B4DC8_curMonkey->targetDist) {
                func_80036404();
                ret = 1;
                D_800B4DC8_curMonkey->flags.w |= 0x400000;
                D_800B4DC8_curMonkey->alerted = 0;
                goto end;
            }
        }
        if ((D_800B4DC0_monkeyNodes[(s16)arg0].unk0 & 0x8000) && D_800B4DC8_curMonkey->targetDist < 0x5DC) {
            D_800B4DC8_curMonkey->flags.w |= 0x400000;
            Monkey_SetAction_80033240(0x42);
            ret = 1;
            D_800B4DC8_curMonkey->alerted = 0;
        } else if (D_800B4DC0_monkeyNodes[(s16)arg0].unk0 & 0x10000) {
            if (Zako_GetStatusBySpawn_80052C6C(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].unk10 / 100) != 2) {
                D_800B4DC8_curMonkey->flags.w |= 0x400000;
                Monkey_SetAction_80033240(0);
                ret = 1;
                D_800B4DC8_curMonkey->alerted = 0;
            }
        }
    }
end:
    if (ret) {
        D_800B4DC8_curMonkey->flags.w |= 0x100000;
    }
    return ret;
}
