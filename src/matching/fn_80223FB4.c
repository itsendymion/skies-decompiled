typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;

s32 collision_chunk_listed_earlier(u8 *record, u32 value,
                s32 record_count, s32 value_count)
{
    s32 i;
    s32 value_remaining;
    u32 *values;

    for (i = 0; i < record_count - 1; i++) {
        values = *(u32 **)(record + 0x18);
        if ((value_remaining = *values) != 0) {
            values++;
            do {
                if (value == *values) {
                    return 1;
                }
                values++;
            } while (--value_remaining > 0);
        }
        record += 0x68;
    }

    values = *(u32 **)(record + 0x18);
    value_remaining = *values;
    if (*values != 0) {
        values++;
        while (value_count > 0) {
            if (value == *values) {
                return 1;
            }
            values++;
            value_count--;
        }
    }
    return 0;
}
