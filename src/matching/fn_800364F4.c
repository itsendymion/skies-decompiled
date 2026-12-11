typedef signed short s16;

typedef struct Records16CountThroughSentinelEntry {
    s16 value;
    unsigned char payload[0xE];
} Records16CountThroughSentinelEntry;

s16 records16_count_through_sentinel(Records16CountThroughSentinelEntry* entries)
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
