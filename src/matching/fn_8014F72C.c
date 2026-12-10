typedef unsigned short u16;
typedef unsigned long size_t;

typedef struct Fn8014F72CSelf {
    char pad_0[0x10];
    u16 value;
    char pad_12[0x1E];
} Fn8014F72CSelf;

extern void *memset(void *dest, int value, size_t count);

/* Zeroes a 0x30-byte block and stores its index at +0x10. */
void ship_block_clear_and_tag(Fn8014F72CSelf *self, int value) {
    memset(self, 0, 0x30);
    self->value = value;
}
