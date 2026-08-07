#include "ctx.h"

typedef struct {
    s8 unk0;
    s8 unk1[0x33];
} Struct800F5440;

extern Struct800F5440 D_800F5440[];
extern void func_80085300(void);

void func_80084B30(void) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        D_800F5440[i].unk0 = 0;
    }
    func_80085300();
}
