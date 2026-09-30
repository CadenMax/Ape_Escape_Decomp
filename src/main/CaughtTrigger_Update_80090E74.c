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

s32 CaughtTrigger_Update_80090E74(Unk80090E74 *trig) {
    s32 count;
    s32 caught;
    s16 need;

    if (trig->unk6 != 0) {
        return 0;
    }
    if (trig->unk8 == 0) {
        caught = Lamp_RoomCaughtCheck_80097534(&count);
        need = trig->unkA;
        if (need < 0 && caught != 0) {
            goto call;
        }
        if (count < need) {
            goto done;
        }
        if (need < 0) {
            goto done;
        }
        goto call;
    } else {
        count = func_800975E4();
        if (count < trig->unkA) {
            goto done;
        }
    }
call:
    Gimmick_Trigger_8008FD10(trig->unkC, trig);
    trig->unk6 = 1;
done:
    trig->unk16 = count;
    return 0;
}
