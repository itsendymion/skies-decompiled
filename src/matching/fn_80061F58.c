typedef unsigned char u8;
typedef unsigned int u32;

extern void *arena_allocate_tracked(int size);
extern void *memset(void *dest, int value, unsigned long count);

int arena_allocate_filled(void * *out, int size, u8 value) {
    void *ptr = arena_allocate_tracked(size);
    *out = ptr;
    ptr = *out;

    while (ptr == 0) {
    }

    while (((u32)ptr & 0x1F) != 0) {
    }

    memset(ptr, value, size);
    return 1;
}
