void *memset(void *dest, int value, unsigned long n);

/* Zeroes (and so disables) a 0x1C-byte InterpState stepped by spring_value_step. */
void spring_value_disable_copy(void *arg0) {
    memset(arg0, 0, 0x1C);
}
