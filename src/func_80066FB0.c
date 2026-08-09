#include "ctx.h"

typedef struct {
    u8 pad[0x8158];
    u16 unk8158;
} Struct800EC410;

extern Struct800EC410 D_800EC410;
extern s32 func_80068BDC(void);

s32 func_80066FB0(void) {
    switch (D_800EC410.unk8158) {
    case 1:
    case 2:
    case 3:
    case 9:
    case 11:
        return 0;
    }
    return func_80068BDC() == 0;
}
