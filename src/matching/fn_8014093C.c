typedef signed char s8;
typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipCommandRecordsDecodeRecord {
    s16 type;
    s16 value;
} ShipCommandRecordsDecodeRecord;

extern u8 *ship_party_record(void);

void ship_command_records_decode(void *arg0, s32 arg1, u32 *arg2, u32 *arg3)
{
    s32 enabled;
    ShipCommandRecordsDecodeRecord *record;
    u32 *out0;
    u32 *out1;
    s32 index;
    s32 type;
    s32 value;
    u8 *state;

    if (arg0 == 0) {
        return;
    }
    if (arg2 == 0) {
        return;
    }
    if (arg3 == 0) {
        return;
    }
    if (arg1 <= 0) {
        return;
    }
    if (arg1 > 8) {
        return;
    }

    record = (ShipCommandRecordsDecodeRecord *)arg0;
    out0 = arg2;
    out1 = arg3;
    index = 0;
    while (index < arg1) {
        type = record->type;
        if (type == 2) {
            enabled = 0;
            state = ship_party_record() + 0x238;
            if (state != 0 && ((s8 *)state)[0x11] >= 2) {
                enabled = 1;
            }
            if (enabled != 0) {
                *out0 = 3;
            } else {
                *out0 = 2;
            }
        } else {
            *out0 = type;
        }
        value = record->value;
        record++;
        out0++;
        index++;
        *out1 = value;
        out1++;
    }
}
