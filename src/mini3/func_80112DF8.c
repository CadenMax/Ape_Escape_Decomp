extern volatile unsigned short *D_80118C64;

void func_80112DF8(void)
{
    unsigned short status;
    do {
        status = D_80118C64[2];
    } while (!(status & 2));
}
