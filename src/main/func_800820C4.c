#include "ctx.h"

typedef struct {
    u8 unk0[0x812A];
    u16 unk812A;
    u16 unk812C;
    u16 unk812E;
} Unk800EC410;

extern Unk800EC410 D_800EC410;

s32 func_800820C4(s32 arg0) {
    switch (arg0) {
    case 2:
        return D_800EC410.unk812A != 0xF;
    case 3:
        return 1;
    case 1:
        return D_800EC410.unk812A != 0xD;
    case 0:
        switch (D_800EC410.unk812E) {
        case 0x13:
        case 0x24:
        case 0x5C:
        case 0x5D:
        case 0x5E:
        case 0x5F:
        case 0x60:
        case 0x61:
        case 0x62:
            return 0;
        }
        return 1;
    }
}
