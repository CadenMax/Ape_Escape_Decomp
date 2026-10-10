#include "ctx.h"

// Save_ProgressByte(1) == 5; ZakoAI_Type1E_CheckAppear does not wake the boss when it is true. 5 is the final state of Gimmick_BossRoom; that byte 1 records that gimmick (i.e. "boss already beaten") is unverified (docs/backlog.md in-game check 39).
s32 TrickCastle_BossDefeated_8013D118(void) {
    return Save_ProgressByte_8009648C(1) == 5;
}
