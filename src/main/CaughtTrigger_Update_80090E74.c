#include "ctx.h"

typedef struct Unk80090E74 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Unk80090E74;

extern s32 Lamp_RoomCaughtCheck_80097534(s32 *);
extern s32 func_800975E4(void);
extern void Gimmick_Trigger_8008FD10(s16, Unk80090E74 *);

s32 CaughtTrigger_Update_80090E74(Unk80090E74 *arg0) {
    s32 sp10;
    s32 temp;
    s16 t;

    if (arg0->unk6 != 0) {
        return 0;
    }
    if (arg0->unk8 == 0) {
        temp = Lamp_RoomCaughtCheck_80097534(&sp10);
        t = arg0->unkA;
        if (t < 0 && temp != 0) {
            goto call;
        }
        if (sp10 < t) {
            goto done;
        }
        if (t < 0) {
            goto done;
        }
        goto call;
    } else {
        sp10 = func_800975E4();
        if (sp10 < arg0->unkA) {
            goto done;
        }
    }
call:
    Gimmick_Trigger_8008FD10(arg0->unkC, arg0);
    arg0->unk6 = 1;
done:
    arg0->unk16 = sp10;
    return 0;
}
