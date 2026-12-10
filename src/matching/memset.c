typedef unsigned int u32;

void __fill_mem(void *destination, int value, u32 length);

__declspec(section ".init") void *memset(void *destination, int value, u32 length) {
    __fill_mem(destination, value, length);
    return destination;
}
