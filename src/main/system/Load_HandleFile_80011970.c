#include "ctx.h"

extern void Tim_LoadList_80068D70(s32);
extern void func_800286EC(s32);
extern void Sound_LoadBank_80086D84(s32);

s32 Load_HandleFile_80011970(s32 kind, s32 dest) {
    switch (kind) {
    case 1:
        Tim_LoadList_80068D70(dest);
        func_800286EC(0);
        break;
    case 2:
        Sound_LoadBank_80086D84(2);
        break;
    case 3:
        Sound_LoadBank_80086D84(1);
        break;
    case 4:
        Sound_LoadBank_80086D84(3);
        break;
    }
    return 0;
}
