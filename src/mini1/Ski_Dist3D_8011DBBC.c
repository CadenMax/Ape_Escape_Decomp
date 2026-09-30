#include "ctx.h"
#include "mini1_inline.h"

s32 Ski_Dist3D_8011DBBC(s32 x, s32 y, s32 z) {
    return dist2d(dist2d(x, y), z);
}
