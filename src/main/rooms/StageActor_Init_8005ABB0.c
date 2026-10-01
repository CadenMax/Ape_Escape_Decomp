#include "ctx.h"

extern u8 D_800AF920_stageActorOff;
extern s32 StageActor_RoomId_8005AB20(void);
extern void func_8013DC68(void);
extern void func_8013D1AC(void);
extern void func_8013DAE8(void);
extern void func_8013DF90(void);
extern void func_8013DA10(void);

void StageActor_Init_8005ABB0(void) {
    D_800AF920_stageActorOff = 0;
    switch (StageActor_RoomId_8005AB20()) {
    case 1:
        func_8013DC68();
        break;
    case 2:
        func_8013D1AC();
        break;
    case 3:
        func_8013DAE8();
        break;
    case 4:
        func_8013DF90();
        break;
    case 5:
        func_8013DA10();
        break;
    }
}
