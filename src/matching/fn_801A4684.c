typedef unsigned int u32;

u32 save_checksum_words(const u32* data, u32 size) {
    u32 checksum;
    u32 i;

    if (data == 0) {
        return 0;
    }

    size >>= 2;
    checksum = 0;
    for (i = 0; i < size; i++) {
        checksum ^= *data++;
    }
    return checksum;
}
