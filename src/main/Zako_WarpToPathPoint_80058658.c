/* Zako_WarpToPathPoint_80058658 - verified byte-identical */
void Zako_WarpToPathPoint_80058658(int arg0, int arg1)
{
    int temp;

    arg1 <<= 16;
    arg1 >>= 13;
    temp = *(int *)(arg0 + 0x90);
    temp += arg1;
    *(int *)(arg0 + 0x24) = *(short *)temp;
    *(int *)(arg0 + 0x28) = *(short *)(temp + 0x2);
    *(int *)(arg0 + 0x2C) = *(short *)(temp + 0x4);
}
