#include "ctx.h"

typedef struct Struct8013C770 {
    u8 unk0[8];
} Struct8013C770;

extern Struct8013C770 D_8013C770_textClutRect;
extern u8 D_8013C788_savedTextClut[];

extern void func_80028998(Struct8013C770 *arg0, u8 *arg1);
extern void func_800286EC(s32 arg0);

void Cutscene_RestoreTextClut_8013AAE0(void) {
    Struct8013C770 sp10;

    sp10 = D_8013C770_textClutRect;
    func_80028998(&sp10, D_8013C788_savedTextClut);
    func_800286EC(0);
}
