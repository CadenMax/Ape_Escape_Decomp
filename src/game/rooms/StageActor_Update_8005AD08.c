#include "ctx.h"

extern u8 D_800AF920_stageActorOff;
extern s32 StageActor_RoomId_8005AB20(void);
extern void func_80140D60(void);
extern void func_8013FD74(void);
extern void func_80140A60(void);
extern void func_8013FA2C(void);
extern void func_8013F464(void);

void StageActor_Update_8005AD08(void) {
    if (D_800AF920_stageActorOff == 0) {
        switch (StageActor_RoomId_8005AB20()) {
        case 1:
            func_80140D60();
            break;
        case 2:
            func_8013FD74();
            break;
        case 3:
            func_80140A60();
            break;
        case 4:
            func_8013FA2C();
            break;
        case 5:
            func_8013F464();
            break;
        }
    }
}
