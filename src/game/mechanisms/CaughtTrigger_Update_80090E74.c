#include "ctx.h"

typedef struct Unk80090E74 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 fired;                          // 1 once unkC has been triggered
    s16 countMode;                      // 0 = the room's caught count (Lamp_RoomCaughtCheck), else Stage_CountCaughtMonkeys
    s16 threshold;                      // count that fires the trigger (< 0: fires when Lamp_RoomCaughtCheck reports all of the room's monkeys caught)
    s16 target;                         // spawn entry triggered
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 count;                          // 0x16 Mechanism.unk16: the caught count
} Unk80090E74;

extern s32 Monkey_RoomCaughtCheck_80097534(s32 *);
extern s32 Stage_CountCaughtMonkeys_800975E4(void);
extern void Mechanism_Trigger_8008FD10(s16, Unk80090E74 *);

// Triggers entry `target` once the caught-monkey count reaches `threshold`, and keeps the count in `count` (+0x16).
s32 CaughtTrigger_Update_80090E74(Unk80090E74 *trig) {
    s32 count;
    s32 caught;
    s16 need;

    if (trig->fired != 0) {
        return 0;
    }

    if (trig->countMode == 0) {
        caught = Monkey_RoomCaughtCheck_80097534(&count);
        need = trig->threshold;
        if ((need < 0 && caught != 0) || (count >= need && need >= 0)) {
            Mechanism_Trigger_8008FD10(trig->target, trig);
            trig->fired = 1;
        }
    } else {
        count = Stage_CountCaughtMonkeys_800975E4();
        if (count >= trig->threshold) {
            Mechanism_Trigger_8008FD10(trig->target, trig);
            trig->fired = 1;
        }
    }

    trig->count = count;
    return 0;
}
