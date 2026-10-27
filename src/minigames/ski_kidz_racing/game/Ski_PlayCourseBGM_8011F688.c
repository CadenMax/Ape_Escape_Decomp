#include "ctx.h"
#include "ski.h"

void Ski_PlayCourseBGM_8011F688(void) {
    if (D_80140440_courseData != 0) {
        Ski_PlayBGM_8011E9FC(0);
    }
}
