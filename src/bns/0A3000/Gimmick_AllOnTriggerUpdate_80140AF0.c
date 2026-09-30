#include "ctx.h"

typedef struct Unk80140AF0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Unk80140AF0;

extern s32 Gimmick_AllListedOn_80140B7C(Unk80140AF0 *arg0);
extern void Gimmick_Trigger_8008FD10(s16 arg0, Unk80140AF0 *arg1);

s32 Gimmick_AllOnTriggerUpdate_80140AF0(Unk80140AF0 *arg0) {
    switch (arg0->unk2) {
    case 0:
        if (Gimmick_AllListedOn_80140B7C(arg0) != 0) {
            Gimmick_Trigger_8008FD10(arg0->unkC, arg0);
            arg0->unk2 = 1;
        }
        break;
    case 1:
        if (Gimmick_AllListedOn_80140B7C(arg0) == 0) {
            Gimmick_Trigger_8008FD10(arg0->unkC, arg0);
            arg0->unk2 = 0;
        }
        break;
    }
    return 0;
}
