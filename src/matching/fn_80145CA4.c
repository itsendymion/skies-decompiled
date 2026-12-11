typedef signed short s16;
typedef unsigned char u8;

typedef struct ShipStatusCounterPositiveRecord {
    u8 pad_00[0x50];
    s16 field_50;
    s16 field_52;
    s16 field_54;
    s16 field_56;
} ShipStatusCounterPositiveRecord;

extern u8 *ship_party_record(void);
extern u8 *ship_side_records(void);

/* Returns 1 when the status counter selected by `kind` (2/3/8/12 ->
   +0x52/+0x50/+0x54/+0x56) of the chosen record is positive. */
int ship_status_counter_positive(int mode, int index, int kind)
{
    int result = 0;
    ShipStatusCounterPositiveRecord *record;

    if (mode == 0) {
        record = (ShipStatusCounterPositiveRecord *)(ship_party_record() + 0x238);
    } else {
        record = (ShipStatusCounterPositiveRecord *)(ship_side_records() + index * 0x10C);
    }

    switch (kind) {
    case 2:
        if (record->field_52 > 0) {
            result = 1;
        }
        break;
    case 3:
        if (record->field_50 > 0) {
            result = 1;
        }
        break;
    case 8:
        if (record->field_54 > 0) {
            result = 1;
        }
        break;
    case 0x0C:
        if (record->field_56 > 0) {
            result = 1;
        }
        break;
    }

    return result;
}
