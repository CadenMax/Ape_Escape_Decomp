#include "ctx.h"

void func_80048450(void) {
    __asm__ volatile(
        "lui $2, %%hi(D_800E6990)\n"
        "\taddiu $4, $2, %%lo(D_800E6990)\n"
        "\tlbu $3, 0x32($4)\n"
        "\taddiu $2, $0, 0x1\n"
        "\tbne $3, $2, 1f\n"
        "\tsb $0, 0x32($4)\n"
        "1:"
        :
        :
    );
}
