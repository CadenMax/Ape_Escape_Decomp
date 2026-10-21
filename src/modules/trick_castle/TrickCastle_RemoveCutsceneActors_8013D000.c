#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];

extern s32 Zako_FindSlotByType_800569E4(s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);

// Reached only from main Cutscene_EndRoomFixup_8005BC30 (room 0x30) after a cutscene; types 0x51/0x64/0x65 all run ZakoAI_Type51_Update_80141C90.
void TrickCastle_RemoveCutsceneActors_8013D000(s32 arg0) {
    s32 slot;

    slot = Zako_FindSlotByType_800569E4(0x64, 1);
    if (slot != -1) {
        Zako_Kill_80051EB8(&D_800E6A20_zako[slot], 0);
    }

    slot = Zako_FindSlotByType_800569E4(0x65, 1);
    if (slot != -1) {
        Zako_Kill_80051EB8(&D_800E6A20_zako[slot], 0);
    }

    slot = Zako_FindSlotByType_800569E4(0x51, 1);
    if (slot != -1) {
        Zako_Kill_80051EB8(&D_800E6A20_zako[slot], 0);
    }
}
