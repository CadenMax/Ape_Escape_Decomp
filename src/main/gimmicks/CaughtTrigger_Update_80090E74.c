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
extern s32 globalLamp_MonkeyDetect_800975E4(void);
extern void Gimmick_Trigger_8008FD10(s16, Unk80090E74 *);

// Triggers entry unkC once the caught-monkey count reaches unkA, and keeps the count in unk16. Probably the lamp
// door of room 0x14's letter (message 25, PAL .bin 0x2A46FA: catch the number of monkeys written on the lamp and
// the door will open): there entry 4 has unkA = 3 and unkC = 3 (a DropDoor), and CountDisplay entry 5 shows its count.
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
        count = globalLamp_MonkeyDetect_800975E4();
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
