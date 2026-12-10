typedef unsigned int u32;

extern void fn_80257B30(void *destination, int value, u32 length);

__declspec(section ".init") void *fn_800033A8(
    void *destination,
    int value,
    u32 length
)
{
    fn_80257B30(destination, value, length);
    return destination;
}
