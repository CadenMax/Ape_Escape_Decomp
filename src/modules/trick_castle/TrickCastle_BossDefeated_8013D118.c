#include "ctx.h"

// Save_ProgressByte(1) == 5; ZakoAI_Type1E_CheckAppear does not wake the boss when it is true. 5 is the final state of Mechanism_BossRoom; byte 1 is "boss already beaten": seen in PCSX-Redux, beating the boss sets byte 1 from 2 to 5 after the stage clear, and with 5 the boss does not wake (in-game tests round 4, 2026-10-09-ingame-tests-round4/S1-verdicts.tsv; backlog check 39).
s32 TrickCastle_BossDefeated_8013D118(void) {
    return Save_ProgressByte_8009648C(1) == 5;
}
