#include "ctx.h"

extern s16 D_801391B6_fadeState;
extern s32 D_80139478_monkeyData;
extern s32 MonkeyBook_MonkeyRecordIndex_801371C0(s32);
extern void Cd_ReadSectors_800113CC(s32, s32, s32, s32);

s32 MonkeyBook_LoadMonkeyData_80137308(s32 monkey)
{
    s32 record;

    D_801391B6_fadeState = 4;
    record = MonkeyBook_MonkeyRecordIndex_801371C0(monkey);
    Cd_ReadSectors_800113CC(0x54, record * 7, 7, D_80139478_monkeyData);
    return 0;
}
