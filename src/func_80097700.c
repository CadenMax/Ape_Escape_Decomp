#include "ctx.h"

extern s16 D_800B3978;
extern s16 D_800B38D0[];

s16 func_80097700(int idx) {
    __asm__("\t.set\tnoreorder\n"
        "\tlui\t$2,%hi(D_800B3978)\n"
        "\tlh\t$2,%lo(D_800B3978)($2)\n"
        "\tjr\t$31\n"
        "\tnop\n"
        "\tlui\t$2,%hi(D_800B38D0)\n"
        "\taddiu\t$2,$2,%lo(D_800B38D0)\n"
        "\tsll\t$4,$4,1\n"
        "\taddu\t$4,$4,$2\n"
        "\tlh\t$2,0($4)\n"
        "\t.set\treorder");
}
