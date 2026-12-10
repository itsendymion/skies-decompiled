void *memset(void *dest, int value, unsigned long n);

void ship_record20_clear(void *dest) {
    memset(dest, 0, 0x14);
}
