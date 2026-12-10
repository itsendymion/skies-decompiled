typedef signed short s16;

typedef struct Fn800364F4Entry {
    s16 value;
    unsigned char payload[0xE];
} Fn800364F4Entry;

s16 records16_count_through_sentinel(Fn800364F4Entry* entries)
{
    s16 count = 0;

    for (;;) {
        if (entries->value < 0) {
            return (s16)(count + 1);
        }
        entries++;
        count++;
    }
}
