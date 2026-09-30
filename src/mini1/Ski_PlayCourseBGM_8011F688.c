#include "ctx.h"

extern s32 D_800BCF08;
extern void Ski_PlayBGM_8011E9FC(s32);

void Ski_PlayCourseBGM_8011F688(void) {
    if (D_800BCF08 != 0) {
        Ski_PlayBGM_8011E9FC(0);
    }
}
