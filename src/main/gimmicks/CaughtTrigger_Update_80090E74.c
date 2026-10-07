#include "ctx.h"

typedef struct Unk80090E74 {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 fired;                          // 1 once unkC has been triggered
    s16 countMode;                      // 0 = the room's caught count (Lamp_RoomCaughtCheck), else globalLamp_MonkeyDetect
    s16 threshold;                      // count that fires the trigger (< 0: any catch in the room)
    s16 target;                         // spawn entry triggered
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 count;                          // 0x16 SpawnEntry.unk16: the caught count
} Unk80090E74;

extern s32 Lamp_RoomCaughtCheck_80097534(s32 *);
extern s32 globalLamp_MonkeyDetect_800975E4(void);
extern void Gimmick_Trigger_8008FD10(s16, Unk80090E74 *);

// Triggers entry unkC once the caught-monkey count reaches unkA, and keeps the count in unk16. Probably the lamp
// door of room 0x14's letter (message 25, PAL .bin 0x2A46FA: catch the number of monkeys written on the lamp and
// the door will open): there entry 4 has unkA = 3 and unkC = 3 (a RiseOnActor), and CountDisplay entry 5 shows its count.
s32 CaughtTrigger_Update_80090E74(Unk80090E74 *trig) {
    s32 count;
    s32 caught;
    s16 need;

    if (trig->fired != 0) {
        return 0;
    }
    if (trig->countMode == 0) {
        caught = Lamp_RoomCaughtCheck_80097534(&count);
        need = trig->threshold;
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
        if (count < trig->threshold) {
            goto done;
        }
    }
call:
    Gimmick_Trigger_8008FD10(trig->target, trig);
    trig->fired = 1;
done:
    trig->count = count;
    return 0;
}
