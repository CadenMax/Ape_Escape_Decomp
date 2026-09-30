#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Pair;

s16 Ski_CompareTime_8011ED9C(Pair *a, Pair *b) {
    if (a->unk0 != b->unk0) {
        return a->unk0 - b->unk0;
    }
    return a->unk2 - b->unk2;
}
