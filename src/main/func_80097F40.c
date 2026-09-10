void *func_80097F40(unsigned int index)
{
    if (index >= 30) {
        return 0;
    }
    return (void *)((0x80102400 + (index << 4)) | 8);
}
