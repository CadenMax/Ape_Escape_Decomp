// DebugMenu_TextLen_8007D30C - verified byte-identical
// Returns length + 1 (p ends one past the NUL); a leading 0x60 code is not counted (its 2 bytes are skipped).
int DebugMenu_TextLen_8007D30C(unsigned char *str) {
    unsigned char *p = str;

    if (*str == 0x60) {
        str += 2;
    }
    while (*p++ != 0) {}
    return p - str;
}
