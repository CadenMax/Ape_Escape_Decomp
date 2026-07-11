/* func_8002B278 - verified byte-identical */
void func_8002B278(char *arg0, char arg1, int arg2)
{
    char *ptr = arg0;
    int count = arg2 - 1;

    if (arg2 != 0)
    {
        do
        {
            *ptr = arg1;
            ptr++;
            count--;
        } while (count != -1);
    }
}
