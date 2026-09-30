#include "ctx.h"

extern s16 D_801391B6_fadeState;
extern s32 D_80139478;
extern s32 MonkeyBook_MonkeyRecordIndex_801371C0(s32);
extern void Cd_ReadSectors_800113CC(s32, s32, s32, s32);

s32 MonkeyBook_LoadMonkeyData_80137308(s32 arg0)
{
    s32 count;

    D_801391B6_fadeState = 4;
    count = MonkeyBook_MonkeyRecordIndex_801371C0(arg0);
    Cd_ReadSectors_800113CC(0x54, count * 7, 7, D_80139478);
    return 0;
}
