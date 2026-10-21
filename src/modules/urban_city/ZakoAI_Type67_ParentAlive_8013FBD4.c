#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x7E];
    u8 type;                            // 0x7E Zako.type
    u8 anim;                            // 0x7F Zako.anim
} Entity;

extern s32 ZakoAI_Type67_FindTwin_8013FB38(Entity *z, s32 arg1, s32 arg2);

s32 ZakoAI_Type67_ParentAlive_8013FBD4(Entity *z) {
    if (z->type == 0x68) {
        return ZakoAI_Type67_FindTwin_8013FB38(z, 0x67, 1);
    }

    return 0;
}
