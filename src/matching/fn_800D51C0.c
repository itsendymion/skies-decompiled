typedef signed short s16;

typedef struct {
    s16 value_00;
    s16 value_02;
} CommandRecordFindKeyRecord;

/* Finds the command record with key `value` in a {length, key} stream;
 * stops at a zero key and returns null when not found. No length bound. */
void *command_record_find_key(CommandRecordFindKeyRecord *record, s16 value) {
    s16 target;

    if (record == 0) {
        goto null_record;
    }
    target = value;
    while (record->value_02 != 0) {
        if (target == record->value_02) {
            break;
        }
        record = (CommandRecordFindKeyRecord *)((char *)record + ((record->value_00 + 1) << 2));
    }
    if ((s16)value == record->value_02) {
        return record;
    }
    return 0;

null_record:
    return 0;
}
