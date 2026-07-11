/* func_80064B58 - verified byte-identical */
int func_80064B58(void)
{
    int temp;
    
    temp = *(int *)0x1F800054;
    return temp & 0xA;
}
