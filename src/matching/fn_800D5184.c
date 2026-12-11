typedef signed short s16;

typedef struct {
    s16 value_00;
    s16 value_02;
} ObjectCommandRecordNextRecord;

/* Returns the next {s16 length, s16 key} command record, or null when the
 * record is null, its key is 0 or `value` (remaining halfword pairs) is
 * not above length + 1. */
void *object_command_record_next(ObjectCommandRecordNextRecord *record, s16 value) {
    void *result = 0;

    if (record != 0 && record->value_02 != 0) {
        s16 current = record->value_00;
        int next = current + 1;

        if (value > next) {
            result = (char *)record + (next << 2);
        }
    }
    return result;
}
