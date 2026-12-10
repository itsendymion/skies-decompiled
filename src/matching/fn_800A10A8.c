/* Returns word +4 of entry `index` in a table of 8-byte entries (for example
 * a frame's delay). The null test on the element address is effectively dead. */
void *pair_table_second_word(void **base, int index) {
    int offset;
    void **slot;

    index <<= 1;
    offset = index + 1;
    offset <<= 2;
    slot = (void **)((char *)base + offset);

    if (slot != 0) {
        return *slot;
    }

    return base;
}
