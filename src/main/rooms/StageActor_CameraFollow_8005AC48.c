#include "ctx.h"

extern u8 D_800AF920_stageActorOff;
extern s32 StageActor_RoomId_8005AB20(void);
extern s32 func_801402D8(s32);
extern s32 func_8013D57C(s32);
extern s32 func_80143854(s32);
extern s32 func_8013F1AC(s32);
extern s32 func_8013E4B4(s32);

s32 StageActor_CameraFollow_8005AC48(s32 arg0) {
    if (D_800AF920_stageActorOff == 0) {
        switch (StageActor_RoomId_8005AB20()) {
        case 0:
            break;
        case 1:
            func_801402D8(arg0);
            return 1;
        case 2:
            if (func_8013D57C(arg0) != 0) {
                return 1;
            }
            break;
        case 3:
            if (func_80143854(arg0) != 0) {
                return 1;
            }
            break;
        case 4:
            if (func_8013F1AC(arg0) != 0) {
                return 1;
            }
            break;
        case 5:
            if (func_8013E4B4(arg0) != 0) {
                return 1;
            }
            break;
        }
    }
    return 0;
}