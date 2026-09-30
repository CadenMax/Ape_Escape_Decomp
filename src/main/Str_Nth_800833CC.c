/* Str_Nth_800833CC - verified byte-identical */
unsigned char *Str_Nth_800833CC(unsigned char *s, int n) {
    int count = 0;

    if (n <= 0) {
        return s;
    }
    do {
        if (*s == 0) {
            count++;
        }
        s++;
    } while (count < n);
    return s;
}
